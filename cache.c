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

/* Main function*/
int main () {

    struct {
        int size_nominal;   // nominal size in bytes
        int words_pb;       // # words per block
        char policy[2];
    } params;


    // Input processing
    char* buffer = NULL;
    size_t buf_size = 0;
    long val;

    while (1) {
        ssize_t res_len;
        char* end_ptr;

        // Prompt for nominal cache size
        printf("Provide the nominal cache size (Bytes): ");
        fflush(stdout);

        res_len = getline(&buffer, &buf_size, stdin);

        // Check if getline succeeded
        if (res_len == -1) {
            free(buffer);
            return EXIT_FAILURE;
        }

        // Convert input string to integer
        errno = 0;
        val = strtol(buffer, &end_ptr, 10);

        // Check whether conversion occurred
        if (buffer == end_ptr) {
            printf("Input mismatch: try a positive integer\n");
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
            printf("Cache size must be greater than 0\n");
            continue;
        }

        params.size_nominal = (int) val;
        break;
    }

    
    free(buffer);


#ifdef DEBUG
    printf("Size processed: %ld\n", val);
#endif


    return 0;


} /* end Main */
