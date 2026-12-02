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


#define BASE 10


long input_processing (const char* prompt);


typedef struct {
    long size_nominal;   // nominal size in bytes
    int words_pb;       // # words per block
    int policy;
    
} cache;

/*****************************************************************************
 * Main function*/
/****************************************************************************/
int main () {

    // Input processing variables

    const char* prompt1 = "Provide the nominal cache size (Bytes): ";
    const char* prompt2 = "Provide the number of words per block (1, 2, 4, 8): ";
    const char* prompt3 = "Provide direct mapped(0) or set associative(1): ";
    const char* prompt4 = "Provide number of blocks per set: ";
    long val = 0;

    // allocate space for the cache structure
    cache *theCache = (cache *) malloc(sizeof(cache));
    if(theCache == NULL){
        fprintf(stderr, "malloc error when allocating space for theCache");
        exit(99);
    }

    // Get the nominal cache size
    val = input_processing(prompt1);
    theCache->size_nominal = val;


    // Get the num. of words per block
    while(1) {
        val = input_processing(prompt2);
        if (val == 1 || val == 2 || val == 4 || val == 8) {
            break;
        } else {
            printf("%ld words per block not allowed\n", val);
        }
    }
    theCache->words_pb = (int) val;

    // gets the policy
    while(1){
        val = input_processing(prompt3);
        if (val > 0 || val <= 1 ){
            break;
        } else {
            printf("%d is an invalid \n", (int) val);
        }
    }
    theCache->policy = (int)val;

    if(val == 1){
        while(1){
            val = input_processing(prompt4);
            
            if(val < theCache->size_nominal / (8 * theCache->words_pb)) {
                break;
            } else {
                printf("Number of blocks per set cannot exceed number of blocks");
            }
        }
    }
    //------------------------------------------------------------------------


#ifdef DEBUG
    printf("Size processed: %ld\n", params.size_nominal);
    printf("Num. words per block processed: %d\n", params.words_pb);
#endif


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
int makeCache(){
    return 0;
}