#include "aggregator.h"

int main(int argc, char *argv[]) {

    if (argc != 3){
        printf("Para agregação: ./aggregator <num_patients> <mode>\n");
        printf("Modo pode ser 'fifo' ou 'binary'.\n");
        return -1;
    }

    else if (argc == 3){
        int result = aggregator(atoi(argv[1]), argv[2]);
        if (result == -1) {
            exit(EXIT_FAILURE); // Sai do programa com erro
            }

        return 0;
    }

    else {
        printf("Número de argumentos inválido.\n");
        return -1;
        exit(EXIT_FAILURE);
    }
}