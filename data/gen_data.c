#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <sys/fcntl.h>
#include <string.h>

#include "functions.h"


// To use just need to compile the file with the functions.c file
// Then run ./gen_data <size_of_sequence> <num_sequences> <output_file>

int main(int argc, char *argv[]) {

    if(argc<3){
        printf("Usage ./gen_data <size_of_sequence> <num_sequences> <output_file>\n");
        return -1;
    }


    int size_sequence = atoi(argv[1]);
    int num_sequences = atoi(argv[2]);
    int res = generateDNASequences(size_sequence, num_sequences, argv[3]);

    return res;
}