// converter.h
#ifndef CONVERTER_H
#define CONVERTER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <errno.h>


#define FIFO_PATH "patient_data_fifo"

// Estrutura para armazenar dados do paciente
typedef struct patient {
    int id; //identificador do utente
    int A; //soma de todos as bases A
    int C; //soma de todos as bases C
    int U; //soma de todos as bases U
    int G; //soma de todos as bases G
} Patient;

int count_patients(const char *input_file);
int check_sequence_size(const char *input_file);
int save_patient(const Patient *p, const char *mode, int fd, int patient_id);

char convert_base(char dna_base);
int process_patients(const char *input_file, int start, int end, int size_of_sequence, const char *mode, int fifo_fd);
int converter(const char *input_file, int size_of_sequence, int num_patients, int num_processes, const char *mode);

#endif