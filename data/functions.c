#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include "functions.h"
#include <sys/fcntl.h>
#include <string.h>

#define DNA_BASES "ACGT"


// Function to generate a random DNA sequence of length n
char* randomDNASequence(int n) {
    int i;
    // Memory is allocated in the function which means that free() must be called by the callee function!
    char* sequence = (char*)malloc((n + 2) * sizeof(char));
    for (i = 0; i < n; i++) {
        sequence[i] = DNA_BASES[rand() % 4];
    }
    sequence[i] = '\n'; // add a new line
    sequence[i+1] = '\0'; // terminate the string
    return sequence;
}


// Function to print a single DNA sequence
void printDNASequence(char v[]) {
    printf("%s", v);
}


// Function to print all DNA sequences
void printDNASequences(char** sequences, int num_sequences) {
    for (int i = 0; i < num_sequences; i++) {
        printDNASequence(sequences[i]);
    }
}

// Function to generate and save all DNA sequence to a file in a separeted line
int generateDNASequences(int size_sequence, int num_sequences, char *filename) {
    //Init random generator seed (static in this case)
    srand(12345);

    // Open the file using the open syscall
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Error opening the file for writing");
        return -1; // Error opening the file
    }

    for (int i = 0; i < num_sequences; i++) {
        //Generate the Sequence
        char* sequence = randomDNASequence(size_sequence);

        // Write the DNA sequence to the file
        ssize_t bytesWritten = write(fd, sequence, strlen(sequence));
        if (bytesWritten < 0) {
            perror("Error writing the file");
            close(fd); // Close the file before returning
            return -1;  // Error writing to the file
        }

        //must free the memory allocated by the randomDNASequence() function ...
        free(sequence);

    }

    // Close the file descriptor
    close(fd);
    return 0; // Success
}