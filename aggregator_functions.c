#include "aggregator.h"

// Função para criar um FIFO
int create_fifo(const char *fifo_path) {
    if (mkfifo(fifo_path, 0666) < 0 && errno != EEXIST) {
        perror("Erro ao criar o FIFO");
        return -1;
    }
    return 0;
}

// Função para leitura de dados de um ficheiro binário
int read_patient_from_file(int i, Patient *patient) {
    
    char filename[50];
    sprintf(filename, "patient_%d.bin", i);
    int input = open(filename, O_RDONLY);
    if (input < 0) {
        perror("Erro ao abrir ficheiro binário");
        return -1;
    }
    if (read(input, patient, sizeof(Patient)) != sizeof(Patient)) {
        perror("Erro ao ler dados do ficheiro binário");
        close(input);
        return -1;
    }
    close(input);
    return 0;
}

// Função para leitura de dados de um fifo
int read_patient_from_fifo(int fifo_fd, Patient *patient) {
    if (read(fifo_fd, patient, sizeof(Patient)) != sizeof(Patient)) {
        perror("Erro ao ler dados do FIFO");
        close(fifo_fd);
        return -1;
    }
    return 0;
}