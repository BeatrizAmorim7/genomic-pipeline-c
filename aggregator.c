#include "aggregator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define FIFO_PATH "patient_data_fifo"

// Programa aggregator
int aggregator(int num_patients, const char *mode) {
    
    // Verifica se o modo está correto (fifo ou binary) -> faz uma cópia do mode e compara com fifo, se for diferente de 0 significa que não são iguais
    if (strcmp(mode, "fifo") != 0 && strcmp(mode, "binary") != 0) {
        fprintf(stderr, "Modo inválido! Use 'fifo' ou 'binary'.\n");
        return -1;
    }

    int fifo_fd = -1;

    // Abrir fifo se necessário
    if (strcmp(mode, "fifo") == 0) {        
        if (create_fifo(FIFO_PATH) < 0) { // Cria o fifo
            return -1;
        }
        fifo_fd = open(FIFO_PATH, O_RDONLY); // Abre o fifo para leitura
        if (fifo_fd < 0) {
            perror("Erro ao abrir o FIFO");
            return -1;
        }
    }

    // Inicializa as variáveis para armazenar as contagens das bases
    int total_A = 0, total_C = 0, total_U = 0, total_G = 0;

    // Para processar todos os pacientes
    for (int i = 1; i <= num_patients; i++) {
        Patient patient;

        // Escolher a função de leitura com base no modo
        if (strcmp(mode, "fifo") == 0) {
            // Lê os dados do paciente a partir do fifo
            if (read_patient_from_fifo(fifo_fd, &patient) < 0) { 
                close(fifo_fd);
                return -1;
            }
        } else if (strcmp(mode, "binary") == 0) {
            // Lê os dados do paciente a partir do arquivo binário
            if (read_patient_from_file(i, &patient) < 0) {
                return -1;
            }
        }

        // Agregar as contagens de bases para o paciente atual
        total_A += patient.A;
        total_C += patient.C;
        total_U += patient.U;
        total_G += patient.G;
    }

    // Escrever os resultados no ficheiro de saída
    int output = open("estatisticas.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (output < 0) {
        perror("Erro ao criar ficheiro de saída");
        return -1;
    }

    // Formata os dados a serem escritos no ficheiro
    char buffer[256];
    int len = snprintf(buffer, sizeof(buffer),
                       "Total Utentes: %d\n"
                       "Total de tipos de base A: %d\n"
                       "Total de tipos de base C: %d\n"
                       "Total de tipos de base U: %d\n"
                       "Total de tipos de base G: %d\n",
                       num_patients, total_A, total_C, total_U, total_G);

    if (write(output, buffer, len) != len) {
        perror("Erro ao escrever dados no arquivo de saída");
        close(output);
        return -1;
    }

    close(output);
    printf("Estatísticas agregadas escritas em 'estatisticas.txt'.\n");
    unlink(FIFO_PATH); // Remove o fifo, caso tenha sido utilizado
    return 0;
}