#include "converter.h"
#define FIFO_PATH "patient_data_fifo"

#include <time.h> // Para medir o tempo

int main(int argc, char *argv[]) {
    if (argc != 6) {  
        printf("Para conversão: ./converter <genomic_file> <size_of_sequence> <number_patients> <num_processes> <mode>\n");
        printf("Modo pode ser 'fifo' ou 'binary'.\n");
        return -1;
    } else {
        struct timespec start, end;

        // Captura o tempo antes do processamento
        clock_gettime(CLOCK_REALTIME, &start);

        // Executa o processamento
        int result = converter(argv[1], atoi(argv[2]), atoi(argv[3]), atoi(argv[4]), argv[5]);
        if (result == -1) {
            exit(EXIT_FAILURE); // Sai do programa com erro
        }

        // Captura o tempo após o processamento
        clock_gettime(CLOCK_REALTIME, &end);

        // Calcula o tempo decorrido em segundos
        double elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

        // Verifica se o tempo decorrido é maior que zero para evitar divisão por zero
        if (elapsed_time <= 0) {
            exit(EXIT_FAILURE);
        }

        // Calcula o número de pacientes processados por segundo
        int num_patients = atoi(argv[3]);
        double patients_per_second = num_patients / elapsed_time;

        printf("Pacientes processados por segundo: %.3f\n", patients_per_second);

        return 0;
    }
}
