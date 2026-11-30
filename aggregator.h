#ifndef AGGREGATOR_H
#define AGGREGATOR_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>

// Estrutura para armazenar dados do paciente
typedef struct patient {
    int id; //identificador do utente
    int A; //soma de todos as bases A
    int C; //soma de todos as bases C
    int U; //soma de todos as bases U
    int G; //soma de todos as bases G
} Patient;

int aggregator(int num_patients, const char *mode);
int create_fifo(const char *fifo_path);
int read_patient_from_file(int i, Patient *patient);
int read_patient_from_fifo(int fifo_fd, Patient *patient);

#endif 