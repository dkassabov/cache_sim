/* ===========================================================================
 * Cache memory simulator - Computer Organization project #4
 *
 * Author:      Denis Kassabov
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


// Cache policies defines for comfort
#define DM 1                // direct-mapped
#define SA 2                // set-associative

// Define the number of status bits we are using
#define STATUS_BITS 1 

long input_processing (const char* prompt);


typedef struct {
    long size_nominal;      // nominal size in bytes
    int words_pb;           // # words per block
    int policy;             // 1 for direct-mapped, 2 for set-associative
    int num_blocks;         // # of blocks
    int num_sets;           // # of sets
    int blocks_per_set;     // # blocks per set
    int num_bits_index;     // # of bits for the index
    int num_bits_offset;    // # of bits for the offset
    int num_bits_tag;       // # of bits for the tag
    int real_size;          // real size the cache will take up
} cache;


// Add prototypes
// int placeWord ();
cache* makeCache(long size_nominal, int words_pb, int policy, int num_blocks, int blocks_per_set);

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
    long size_nominal = 0;
    int words_pb = 0;
    int policy = 0;
    int num_blocks = 0;
    int blocks_per_set = 0;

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
                       "%ld-byte cache can hold\n",
                       size_nominal);
                continue;
            }
            break;
        } else {
            printf("%d words per block not allowed\n", words_pb);
        }
    }

    // calculate number of blocks
    num_blocks = (int) (size_nominal / (4 * words_pb));


    // gets the policy
    while(1){
        policy = input_processing(prompt3);
        if (policy == DM || policy == SA){
            break;
        } else {
            printf("%d is an invalid \n", (int) policy);
        }
    }


    // gets number of blocks per set
    if (policy == SA){
        while(1){
            blocks_per_set = (int)input_processing(prompt4);
            if(policy <= num_blocks) {
                break;
            } else {
                printf("Number of blocks per set cannot exceed number of blocks\n");
            }
        }
    }    


    cache *theCache = makeCache(size_nominal, words_pb, policy, num_blocks, blocks_per_set);

// STEP 2; OUTPUTTING CACHE
    if(theCache->policy == SA){
        printf("\n--------------------------------------------------------\n"
                    "Cache Status:\n"
                    "Number of blocks in cache: %d\n"
                    "Number of sets: %d\n"
                    "Addressing partitions:\n"
                    "\tNumber of bits for index: %d\n"
                    "\tNumber of bits for offset: %d\n"
                    "\tNumber of bits for tag: %d\n"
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
                    "\tNumber of bits for tag: %d\n"
                    "Real size:%d\n", 
                    theCache->num_blocks,
                    theCache->num_bits_index,
                    theCache->num_bits_offset,
                    theCache->num_bits_tag,
                    theCache->real_size
                );
    }
    //------------------------------------------------------------------------


#ifdef DEBUG
    printf("Size processed: %ld\n", params.size_nominal);
    printf("Num. words per block processed: %d\n", params.words_pb);
#endif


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


/*
    places a word address in the cache, noting if it's a hit or a miss
    returns 0 if placing was successful
    
*/
int placeWord(){
    return 0;
}


/*
    creates the structure for the cache
    returns 0 if creation was successful
*/
cache* makeCache(long size_nominal, int words_pb, int policy, int num_blocks, int blocks_per_set){

    // allocate space for the cache
    cache *theCache = (cache *) malloc(sizeof(cache));
    if(theCache == NULL){
        fprintf(stderr, "malloc error when allocating space for theCache");
        exit(99);
    }
    // values gotten from the user in main
    theCache->size_nominal = size_nominal;
    theCache->words_pb = words_pb;
    theCache->policy = policy;
    theCache->num_blocks = num_blocks;
    theCache->blocks_per_set = blocks_per_set;
    
    // check if number of sets needs to be determined
    if(policy == SA){
        theCache->num_sets = (int) (num_blocks / blocks_per_set);
    }

    // calculates bits for the index
    theCache->num_bits_index = (int) log2(num_blocks);

    // calculates bits for the offset
    theCache->num_bits_offset = (int) log2(4 * words_pb);
    
    // calculates bits for the tag
    theCache->num_bits_tag = WORD_LEN - (theCache->num_bits_index + theCache->num_bits_offset);

    // calculates the real size of the cache
    theCache->real_size = size_nominal + (num_blocks * 
        (STATUS_BITS + theCache->num_bits_tag)) / BYTE_LEN;

    return theCache;
}

       

