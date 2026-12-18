#include "converter.h"

#define MAX_BUFFER_SIZE 1000000

// Função para contar o número de linhas (pacientes) no ficheiro
int count_patients(const char *input_file) {
    int fd = open(input_file, O_RDONLY);
    if (fd < 0) {
        perror("Erro ao abrir o ficheiro");
        return -1;
    }

    int num_patients = 0;
    char buffer[MAX_BUFFER_SIZE];
    ssize_t bytes_read;
    while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        for (ssize_t i = 0; i < bytes_read; i++) {
            if (buffer[i] == '\n') {
                num_patients++;
            }
        }
    }

    if (bytes_read < 0) {
        perror("Erro ao ler o ficheiro");
        close(fd);
        return -1;
    }

    close(fd);
    return num_patients;
}


// Função para verificar se o tamanho da sequência está correto
int check_sequence_size(const char *input_file) {
    int fd = open(input_file, O_RDONLY);
    if (fd < 0) {
        perror("Erro ao abrir o ficheiro");
        return -1;
    }

    char buffer[MAX_BUFFER_SIZE];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read < 0) {
        perror("Erro ao ler o ficheiro");
        close(fd);
        return -1;
    }

    // Verificar o tamanho da sequência da primeira linha
    ssize_t length = 0;
    for (ssize_t i = 0; i < bytes_read; i++) {
        if (buffer[i] == '\n') {
            break;
        }
        length++;
    }

    close(fd);
    return length;
}


// Função para gravar os dados do paciente em arquivos binários ou FIFO
int save_patient(const Patient *p, const char *mode, int fd, int patient_id) {
    if (strcmp(mode, "binary") == 0) {
        char filename[50];
        sprintf(filename, "patient_%d.bin", patient_id);
        int output_fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (output_fd < 0) {
            perror("Erro ao criar ficheiro binário");
            return -1;
        }
        if (write(output_fd, p, sizeof(Patient)) != (ssize_t)sizeof(Patient)){
            perror("Erro ao escrever no ficheiro binário");
            close(output_fd);
            return -1;
        }
        close(output_fd);
    } else if (strcmp(mode, "fifo") == 0) {
        if (write(fd, p, sizeof(Patient)) != (ssize_t)sizeof(Patient)) {
            perror("Erro ao escrever no FIFO");
            return -1;
        }
    }
    return 0;
}
