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

/* Main function*/
int main () {

    struct {
        int size_nominal;   // nominal size in bytes
        int words_pb;       // # words per block
        char policy[2];
    } params;


    // Input processing
    int input_processed = 0;
    char* buffer = NULL;
    char* start_ptr = buffer;
    double val;

    while (!input_processed) {

        char* end_ptr = start_ptr;
        size_t buf_size = 0;
        size_t ret;
        //int ret;

        // Prompt for nominal cache size
        printf("Provide the nominal cache size (Bytes): ");
        //ret = scanf("%d", &size_tmp);
        ret = getline(&buffer, &buf_size, stdin);
        //val = strtod(start_ptr, &end_ptr);

#ifdef DEBUG
        printf("val contains %f\n", val);
        printf("buffer contains %s\n", buffer);
        printf("getline returned %ld\n", ret);
#endif

        if (ret == 0) {
            printf("Input mismatch: try a positive integer\n");
            fflush(stdin);
            continue;
        }

        if (val < 0) {
            printf("Size cannot be negative, try again\n");
            continue;
        }

        input_processed = 1;
    }

#ifdef DEBUG
    printf("Size processed: %f\n", val);
#endif

    return 0;

} /* end Main */
