/* ===========================================================================
 * Cache memory simulator - Computer Organization project #4
 *
 * Authors:     Tyler Flack
 *              Denis Kassabov
 *              Adam Levin
 *              Anthony Rosati
 *              Jack Zukowski
 *
 * Company:     Rochester Institute of Technology
 * Email:       drk6462@rit.edu
 *
 * Description: A simulator for cache memory with configurable parameters,
 *              including
 *
 *                  - mapping policy (DM vs. set associative)
 *                  - # words per block
 *                  - # blocks per set (if set associative)
 *                  
 * =========================================================================*/

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>


#define BASE 10
#define BYTE_LEN 8
#define WORD_LEN 32         // word address length in bits

#define SIZE_MIN 4          // minimum cache size in bytes

#define STATUS_BITS 1       // number of status bits, we only use the valid bit

// Cache policies defines for comfort
#define DM 1                // direct-mapped
#define SA 2                // set-associative


typedef struct {
    unsigned int valid;         // valid bit if in-use
    unsigned int tag;           // tag
    unsigned int *words;        // pointer to words block holds
    unsigned long last_used;    // timestamp for LRU policy

} block;

typedef struct {
    block *blocks;              // each set is a list of blocks

} set;

typedef struct {
    unsigned long size_nominal;      // nominal size in bytes
    unsigned int words_pb;           // # words per block
    unsigned int policy;             // 1 for direct-mapped, 2 for set-associative
    unsigned int num_blocks;         // # of blocks
    unsigned int num_sets;           // # of sets
    unsigned int blocks_per_set;     // # blocks per set
    unsigned int num_bits_index;     // # of bits for the index
    unsigned int num_bits_offset;    // # of bits for the offset
    unsigned int num_bits_tag;       // # of bits for the tag
    unsigned int real_size;          // real size the cache will take up
    unsigned long access_count;      // access count for all blocks that is compared for LRU policy
    block *blocks;                   // cache struct for DM, list of blocks
    set *sets;                       // cache struct for SA, list of sets
    
} cache;


// Define function prototypes
cache* make_cache(unsigned long size_nominal, unsigned int words_pb, unsigned int policy, unsigned int num_blocks, unsigned int blocks_per_set);
int place_words(cache *theCache, unsigned int word_address);
long input_processing (const char* prompt);
void clear_cache(cache *theCache);
void print_cache_values(cache *theCache);
void print_cache(cache *theCache);
void print_menu();


/*****************************************************************************
 * Main function*/
/****************************************************************************/
int main (int argc, char* argv[]) {

// STEP 1: INITIALIZATION
    // Input processing variables
    const char* prompt1 = "Provide the nominal cache size (Bytes): ";
    const char* prompt2 = "Provide the number of words per block (1, 2, 4, 8): ";
    const char* prompt3 = "Provide direct mapped(1) or set associative(2): ";
    const char* prompt4 = "Provide number of blocks per set: ";
    unsigned long size_nominal = 0;
    unsigned int words_pb = 0;
    unsigned int policy = 0;
    unsigned int num_blocks = 0;
    unsigned int blocks_per_set = 0;

    // Get the nominal cache size
    while (1) {
        size_nominal = input_processing(prompt1);
        if (size_nominal < SIZE_MIN) {
            printf("Invalid size - need at least %d bytes\n", SIZE_MIN);
        } else if (size_nominal % SIZE_MIN != 0) {
            printf("Cache size must be a multiple of %d\n", SIZE_MIN);
        } else {
            break;
        }
    }


    // Get the num of words per block
    while(1) {
        words_pb = input_processing(prompt2);
        if (words_pb == 1 || words_pb == 2 || words_pb == 4 || words_pb == 8) {
            if (words_pb > size_nominal/SIZE_MIN) {
                printf("Number of blocks cannot exceed max. words "
                       "%lu-byte cache can hold\n",
                       size_nominal);
                continue;
            } else {
                // Check if there are any leftover bytes
                if (size_nominal % (4 * words_pb) != 0) {
                    printf("Num. blocks must span the entire %ld Bytes\n",
                           size_nominal);
                    continue;
                }
            }
            break;
        } else {
            printf("%u words per block not allowed\n", words_pb);
        }
    }

    // calculate number of blocks
    num_blocks = (unsigned int) (size_nominal / (4 * words_pb));

    // gets the policy
    while(1){
        policy = input_processing(prompt3);
        if (policy == DM || policy == SA){
            break;
        } else {
            printf("%u is an invalid \n", (unsigned int) policy);
        }
    }

    // gets number of blocks per set
    if (policy == SA){
        while(1){
            blocks_per_set = (unsigned int)input_processing(prompt4);
            if(blocks_per_set <= num_blocks) {
                break;
            } else {
                printf("Number of blocks per set cannot exceed number of blocks\n");
            }
        }
    }    

    // create the cache
    cache *theCache = make_cache(size_nominal, words_pb, policy, num_blocks, blocks_per_set);


// STEP 2; OUTPUTTING CACHE
    print_cache_values(theCache);

#ifdef DEBUG
    printf("Size processed: %ld\n", params.size_nominal);
    printf("Num. words per block processed: %d\n", params.words_pb);
#endif


// Define variables used in the main loop
    int option = 0;         // option chosen by user
    int words_placed = 0;   // number of words placed in cache
    int hits = 0;           // number of hits we have had
    int simluation_words[10] = {4, 12, 8, 9, 33, 128, 19, 8, 77, 89};

// Run the main loop
    while(option != 6){
        // every iteration print the menu and get an input from the user
        print_menu();  
        option = (int)input_processing("Select option: ");
        switch(option){
            // place a word given, update the number of hits and words placed
            case 1:
                if(place_words(theCache, (unsigned int)input_processing("Word address to place in cache(int): "))){
                    printf("\nhit\n\n");
                    hits++;
                }
                else{
                    printf("\nmiss\n\n");
                }
                words_placed++;
                break;

            // print the cache as ascii to terminal
            case 2:
                print_cache(theCache);
                break;

            // clear the cache and all associated values
            case 3:
                clear_cache(theCache);
                words_placed = 0;
                hits = 0;
                printf("\nThe cache has been cleared\n\n");
                break;

            // print the hit and miss rate of the current cache contents
            case 4:
                if (words_placed == 0){
                    printf("\nNo words placed yet!\n\n");
                    break;
                }
                printf("\nHit rate: %.2f%%\n", ((double)hits/words_placed) * 100.0);
                printf("\nMiss rate: %.2f%%\n\n", ((double)(words_placed - hits)/words_placed) * 100.0);
                break;
            
            // simluation mode
            case 5:
                // clear the cache first
                clear_cache(theCache);
                words_placed = 0;
                hits = 0;

                // simulate the placing of all words in simluation_words
                for(int a = 0; a < sizeof(simluation_words) / sizeof(simluation_words[0]); a++){
                    if(place_words(theCache, (unsigned int)simluation_words[a])){
                        printf("\nhit\n\n");
                        hits++;
                    }
                    else{
                        printf("\nmiss\n\n");
                    }
                    words_placed++;
                }
                // print the cache
                print_cache(theCache);

                // print the hit and miss rate
                printf("\nHit rate: %.2f%%\n", ((double)hits/words_placed) * 100.0);
                printf("\nMiss rate: %.2f%%\n\n", ((double)(words_placed - hits)/words_placed) * 100.0);
                break;

            // exit the program
            case 6:
                printf("Exiting...\n");
                break;

            // invalid option
            default:
                printf("Invalid menu option\n");
                break;
        }
    }
    
    // cleanup
    free(theCache);
    return 0;

} /* end Main */


/*****************************************************************************
 * Input processing 
 ****************************************************************************/
long input_processing (const char* prompt) {
    char* buffer = NULL;
    char* end_ptr;
    size_t buf_size = 0;
    ssize_t res_len;
    long val;

    while (1) {

        printf("%s", prompt);
        fflush(stdout);
        res_len = getline(&buffer, &buf_size, stdin);

        // Check if getline succeeded
        if (res_len == -1) {
            free(buffer);
            fprintf(stderr, "getline() failed at line #%d\n", __LINE__);
            exit (EXIT_FAILURE);
        }

        // Convert input string to integer
        errno = 0;
        val = strtol(buffer, &end_ptr, BASE);

        // Check whether conversion occurred
        if (buffer == end_ptr) {
            printf("Input mismatch: try a positive integer\n");
            continue;
        }

        // Check whether the value is out of range
        if (errno == ERANGE) {
            printf("Value is out of range (max: %ld)\n", LONG_MAX);
            continue;
        }

        // Skip trailing whitespaces
        while (isspace((unsigned char)*end_ptr)) {
            end_ptr++;
        }

        // Check for unconverted characters
        if (*end_ptr != '\0') {
            printf("Input mismatch: try a positive integer\n");
            continue;
        }

        // Check whether the value if positive
        if (val <= 0) {
            printf("Value must be greater than 0\n");
            continue;
        }

        break;
    }


    free(buffer);
    return val;
}


/*****************************************************************************
 * Place Words - places a word address in the cache
   returns 0 if placing is a miss
   returns 1 if placing is a hit
 ****************************************************************************/
int place_words(cache *theCache, unsigned int word_address){

    // Extract address components
    // Offset = and the address with the bitmask of the offset(bitshift by number of buts and subtract 1)
    unsigned int offset = word_address & (((unsigned int)1 << theCache->num_bits_offset) - 1);
    // Index = bit shifting right by the number of offset bits to truncate them
    // then applying a bitmask for the number of index bits(bitshift by number of buts and subtract 1)
    unsigned int index = (word_address >> theCache->num_bits_offset) &
                         (((unsigned int)1 << theCache->num_bits_index) - 1);
    // Tage = bit shifting right to remove the index and offset
    unsigned int tag = word_address >> (theCache->num_bits_offset +
                                   theCache->num_bits_index);

    // Calculate the starting address of the block
    // Each word is 4 bytes
    unsigned int block_start = word_address - offset;

    // Update the cache access counter 
    theCache->access_count++;

    // Direct Mapped check for a hit
    if (theCache->policy == DM) {

        // Direct mapping uses index to point to block 
        // Check for a cache hit by comparing tags
        // There can only be one tag per block in DM
        if (theCache->blocks[index].valid &&
            theCache->blocks[index].tag == tag) {
            
            // DM does not need an LRU policy 
            printf("Cache hit! Block %u\n", index);
            return 1;
        }

        // cache miss - place the word, set the valid bit, tag, and words
        else{
            theCache->blocks[index].valid = 1;
            theCache->blocks[index].tag = tag;
            
            // Load every word in the block
            for (int i = 0; i < theCache->words_pb; i++) {
                theCache->blocks[index].words[i] =
                    block_start + (i * 4);
            }
            printf("Cache miss! Word placed in cache.\n");
            return 0;
        }

        // error case
        return -1;
    }

    // Set Associative check for a hit
    else if (theCache->policy == SA) {

        // Search through blocks in the indexed set
        for (int i = 0; i < theCache->blocks_per_set; i++) {

            // Check for cache hit
            if (theCache->sets[index].blocks[i].valid &&
                theCache->sets[index].blocks[i].tag == tag) {

                // Update LRU timestamp
                theCache->sets[index].blocks[i].last_used = theCache->access_count;
                printf("Cache hit! Set %u, Way %d\n", index, i);
                return 1;
            }
        }

        // On a miss, find first available block by looking for a valid bit of 0
        int available = -1;

        for (int i = 0; i < theCache->blocks_per_set; i++) {
            
            // if valid bit of 0 found then avaliable block found
            if (!theCache->sets[index].blocks[i].valid) {
                available = i;
                break;
            }
        }

        // Find the block with the oldest timestamp to replace
        for (int i = 0; i < theCache->blocks_per_set; i++) {

            // update the avalibale block to the oldest timestamp
            if (theCache->sets[index].blocks[i].last_used <
                theCache->sets[index].blocks[available].last_used) {

                available = i;
            }
        }

        // place the word, set the valid bit, tag, and words
        theCache->sets[index].blocks[available].valid = 1;
        theCache->sets[index].blocks[available].tag = tag;

        // Update LRU timestamp
        theCache->sets[index].blocks[available].last_used = theCache->access_count;
        
        // Load every word in the block
        for (int i = 0; i < theCache->words_pb; i++) {

            theCache->sets[index].blocks[available].words[i] =
                block_start + (i * 4);
        }
        theCache->sets[index].blocks[available].words[offset] = word_address;
        printf("Cache miss! Word placed in cache.\n");
        return 0;
        
    }

    // error case
    return -1;
}


/*****************************************************************************
 * Make Cache - initializes an instance of the cache struct
 ****************************************************************************/
cache* make_cache(unsigned long size_nominal, unsigned int words_pb, unsigned int policy, unsigned int num_blocks, unsigned int blocks_per_set){

    // allocate space for the cache
    cache *theCache = (cache *) calloc(1, sizeof(cache));
    if(theCache == NULL){
        fprintf(stderr, "malloc error when allocating space for theCache");
        exit(99);
    }

    // initialize pointers for DM and SA
    theCache->blocks = NULL;
    theCache->sets = NULL;

    // values gotten from the user in main
    theCache->size_nominal = size_nominal;
    theCache->words_pb = words_pb;
    theCache->policy = policy;
    theCache->num_blocks = num_blocks;
    theCache->blocks_per_set = blocks_per_set;

    // values that need to be calulated
    
    // check if number of sets needs to be determined
    if(policy == SA){
        theCache->num_sets = (unsigned int) (num_blocks / blocks_per_set);

        if (theCache->num_sets <= 0) {
            fprintf(stderr, "Invalid # sets: %d\n", theCache->num_sets);
            exit(99);
        }

        // in SA the index points to the set
        double temp = log2((double) theCache->num_sets);
        if (temp != floorf(temp)) {
            fprintf(stderr, "Invalid # index bits: %f try another cache configuration?\n", temp);
            exit(99);
        }
        theCache->num_bits_index = (unsigned int) log2(theCache->num_sets);
    }

    // calculates bits for the index in DM
    else if(policy == DM){
        double temp = log2((double) num_blocks);
        if (temp != floorf(temp)) {
            fprintf(stderr, "Invalid # intex bits: %f, try another cache configuration?\n", temp);
            exit(99);
        }
        theCache->num_bits_index = (unsigned int) log2(num_blocks);
    }

    // calculates bits for the offset
    theCache->num_bits_offset = (unsigned int) log2(4 * words_pb);
    
    // calculates bits for the tag
    theCache->num_bits_tag = WORD_LEN - (theCache->num_bits_index + theCache->num_bits_offset);

    // calculates the real size of the cache
    theCache->real_size = size_nominal + (num_blocks * 
        (STATUS_BITS + theCache->num_bits_tag)) / BYTE_LEN;


    // for a DM cache we use the blocks as cache lines
    if (policy == DM) {
        // Allocate array of cache blocks
        theCache->blocks = calloc(num_blocks, sizeof(block));
        
        // Check for failed malloc on the block array
        if (theCache->blocks == NULL) {
            fprintf(stderr, "malloc error allocating blocks\n");
            free(theCache);
            exit(99);
        }

        // Initialize each block
        for (int i = 0; i < num_blocks; i++) {

            theCache->blocks[i].valid = 0;
            theCache->blocks[i].tag = 0;
            theCache->blocks[i].words =
                calloc(words_pb, sizeof(unsigned int));

            // Check for failed malloc on the word array
            if (theCache->blocks[i].words == NULL) {
                fprintf(stderr, "malloc error allocating block words\n");
                free(theCache);
                exit(99);
            }
        }
    }

    // for a SA cache we use the sets as cache lines
    else if (policy == SA) {
        // Allocate array of sets
        theCache->sets = calloc(theCache->num_sets, sizeof(set));
        // Check for failed malloc on the set array
        if (theCache->sets == NULL) {
            fprintf(stderr, "malloc error allocating sets\n");
            free(theCache);
            return NULL;
        }

        // Initialize each set
        for (int i = 0; i < theCache->num_sets; i++) {

            // Allocate blocks belonging to this set
            theCache->sets[i].blocks =
                calloc(blocks_per_set, sizeof(block));

            // Check for failed malloc on the block array for this set
            if (theCache->sets[i].blocks == NULL) {
                fprintf(stderr, "malloc error allocating set blocks\n");
                free(theCache);
                return NULL;
            }

            // Initialize each block in this set
            for (int j = 0; j < blocks_per_set; j++) {

                block *theBlock = &theCache->sets[i].blocks[j];

                theBlock->valid = 0;
                theBlock->tag = 0;

                theBlock->words =
                    calloc(words_pb, sizeof(unsigned int));
                
                // Check for failed malloc on the word array for this block
                if (theBlock->words == NULL) {
                    fprintf(stderr, "malloc error allocating block words\n");
                    free(theCache);
                    return NULL;
                }
            }
        }
    }

    return theCache;
}


/*****************************************************************************
 * Clear Cache - clears all values placed in the cache and associated tracking variables
 ****************************************************************************/
void clear_cache(cache *theCache) {

    // reset the access count
    theCache->access_count = 0;

    // If direct mapped
    if (theCache->policy == DM) {  

        // set each blocks valid bit and tag to 0
        for (int i = 0; i < theCache->num_blocks; i++) {
            
            theCache->blocks[i].valid = 0;
            theCache->blocks[i].tag = 0;

            // set each word in each block to 0
            for (int j = 0; j < theCache->words_pb; j++) {
                theCache->blocks[i].words[j] = 0;
            }
        }
    }

    // if Set Associative
    else if (theCache->policy == SA) {
        // for each set 
        for (int i = 0; i < theCache->num_sets; i++) {

            // set each blocks valid bit and tag to 0
            for (int j = 0; j < theCache->blocks_per_set; j++) {
              
                theCache->sets[i].blocks[j].valid = 0;
                theCache->sets[i].blocks[j].tag = 0;
                theCache->sets[i].blocks[j].last_used = 0;

                // set each word in each block to 0
                for (int k = 0; k < theCache->words_pb; k++) {
                    theCache->sets[i].blocks[j].words[k] = 0;
                }
            }
        }
    }
}


/*****************************************************************************
 * Print Cache Values - helped function for main to print cache information once created
 ****************************************************************************/
void print_cache_values(cache *theCache){
    if(theCache->policy == SA){
        printf("\n--------------------------------------------------------\n"
                    "Cache Status:\n"
                    "Number of blocks in cache: %d\n"
                    "Number of sets: %d\n"
                    "Addressing partitions:\n"
                    "\tNumber of bits for index: %d\n"
                    "\tNumber of bits for offset: %d\n"
                    "\tNumber of bits for tag: %d\n\n"
                    "Real size:%d\n", 
                    theCache->num_blocks,
                    theCache->num_sets,
                    theCache->num_bits_index,
                    theCache->num_bits_offset,
                    theCache->num_bits_tag,
                    theCache->real_size
                );
    } else {
        printf("-------------------------------------------------------\n"
                    "Cache Status:\n"
                    "Number of blocks in cache: %d\n"
                    "Addressing partitions:\n"
                    "\tNumber of bits for index: %d\n"
                    "\tNumber of bits for offset: %d\n"
                    "\tNumber of bits for tag: %d\n\n"
                    "Real size:%d\n", 
                    theCache->num_blocks,
                    theCache->num_bits_index,
                    theCache->num_bits_offset,
                    theCache->num_bits_tag,
                    theCache->real_size
                );
    }
}


/*****************************************************************************
 * Print Cache - displays the current cache on the terminal in ascii
 ****************************************************************************/
void print_cache(cache *theCache) {

    printf("\n");
    printf("============================================\n");
    printf("                    CACHE                   \n");
    printf("============================================\n");

    // DIRECT MAPPED
    if (theCache->policy == DM) {

        printf("Mapping: Direct Mapped\n");
        printf("Blocks: %d | Words per block: %d\n\n",
               theCache->num_blocks, theCache->words_pb);

        printf("%-10s %-10s %-12s", "Block", "Valid", "Tag");

        for (int j = 0; j < theCache->words_pb; j++) {
            printf(" Word %-8d", j);
        }

        printf("\n------------------------------------------------------------\n");

        for (int i = 0; i < theCache->num_blocks; i++) {

            printf("%-10d %-10d ", i,
                   theCache->blocks[i].valid);

            if (theCache->blocks[i].valid) {
                printf("0x%08X ", theCache->blocks[i].tag);

                for (int j = 0; j < theCache->words_pb; j++) {
                    printf("%-13u ", theCache->blocks[i].words[j]);
                }

            } else {
                printf("%-13s ", "--------");

                for (int j = 0; j < theCache->words_pb; j++) {
                    printf("%-13s ", "--------");
                }
            }

            printf("\n");
        }
    }

    // SET ASSOCIATIVE
    else if (theCache->policy == SA) {

        printf("Mapping: Set Associative\n");
        printf("Sets: %d | Ways: %d | Words per block: %d\n\n",
               theCache->num_sets,
               theCache->blocks_per_set,
               theCache->words_pb);

        printf("%-10s %-10s %-12s", "Way", "Valid", "Tag");

        for (int j = 0; j < theCache->words_pb; j++) {
            printf(" Word %-8d", j);
        }

        printf("\n");

        for (int i = 0; i < theCache->num_sets; i++) {

            printf("\nSET %d\n", i);
            printf("------------------------------------------------------------\n");

            for (int j = 0; j < theCache->blocks_per_set; j++) {

                printf("%-10d %-10d ", j,
                       theCache->sets[i].blocks[j].valid);

                if (theCache->sets[i].blocks[j].valid) {

                    printf("0x%08X ",
                           theCache->sets[i].blocks[j].tag);

                    for (int k = 0; k < theCache->words_pb; k++) {
                        printf("%-13u ",
                               theCache->sets[i].blocks[j].words[k]);
                    }

                } else {

                    printf("%-13s ", "--------");

                    for (int k = 0; k < theCache->words_pb; k++) {
                        printf("%-13s ", "--------");
                    }
                }

                printf("\n");
            }
        }
    }

    printf("\n============================================\n");
}

/*****************************************************************************
 * Print Menu - helper function for main to print menu options to user
 ****************************************************************************/
void print_menu(){
    printf("\n");
    printf("============================================\n");
    printf("                  Menu                      \n");
    printf("============================================\n");
    printf("1. Place a word address\n");
    printf("2. Print cache contents\n");
    printf("3. Clear cache contents\n");
    printf("4. Print hit and miss rates of current cache contents\n");
    printf("5. Run Simulation Mode\n");
    printf("6. Exit\n");
    printf("--------------------------------------------\n");
}
