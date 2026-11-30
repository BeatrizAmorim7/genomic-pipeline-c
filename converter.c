#include "converter.h"

// Função para converter uma base de DNA numa base de mRNA
char convert_base(char dna_base) {
    switch (dna_base) {
        case 'A':
            return 'U';
        case 'T':
            return 'A';
        case 'C':
            return 'G';
        case 'G':
            return 'C';
        default:
            return '\0';
    }
}


// Função para processar os pacientes
// fifo_fd é o FIFO já aberto pelo processo pai (ou -1 no modo binário)
int process_patients(const char *input_file, int start, int end, int size_of_sequence, const char *mode, int fifo_fd) {
    // Abrir o ficheiro de entrada para leitura
    int input_fd = open(input_file, O_RDONLY);
    if (input_fd < 0) {
        perror("Erro ao abrir o ficheiro");
        return -1;
    }


    // Aloca memória para armazenar uma sequência de DNA
    char *buffer = malloc(size_of_sequence+1);
    if (buffer == NULL) {
        perror("Erro ao alocar memória");
        close(input_fd);
        return -1;}

    // Posiciona o ponteiro do arquivo para o início do paciente
    lseek(input_fd, (start - 1) * (size_of_sequence+1), SEEK_SET);

    // Processar os pacientes
    for (int i = start; i <= end; i++) {
        ssize_t bytes_read = read(input_fd, buffer, size_of_sequence+1);
        if (bytes_read < 0) {
            printf("Erro na leitura do paciente %d\n", i);
            free(buffer);
            close(input_fd);
            return -1;
        }

       // Inicializa os dados do paciente
        Patient p;
        p.id = i;
        p.U = p.A = p.G = p.C = 0;

        // Conta as bases de RNA na sequência lida
        for (int j = 0; j<size_of_sequence; j++) {
            char rna_base = convert_base(buffer[j]); // Converte base de DNA para RNA
            if (rna_base == 'U') {
                p.U++; 
            } else if (rna_base == 'A') {
                p.A++;
            } else if (rna_base == 'G') {
                p.G++;
            } else if (rna_base == 'C') {
                p.C++;
            }
        }

        /* Verificar que os ficheiros estão a ser criados com o número certo de bases e pacientes 
        printf("Paciente ID: %d\n", p.id);
        printf("Bases A: %d\n", p.A);
        printf("Bases C: %d\n", p.C);
        printf("Bases U: %d\n", p.U);
        printf("Bases G: %d\n", p.G);*/

        // Salva os dados do paciente (no modo fifo ou binário)
        if (save_patient(&p, mode, fifo_fd, i) < 0) {
            free(buffer);
            close(input_fd);
            return -1;
        }
    }

    free(buffer);
    close(input_fd);
    return 0;
}


// Programa converter
int converter(const char *input_file, int size_of_sequence, int num_patients, int num_processes, const char *mode) {

    // Validar número de pacientes
    int actual_patients = count_patients(input_file);
    if (num_patients != actual_patients) {
        printf("Erro: O número de pacientes fornecido (%d) não corresponde ao número de linhas no ficheiro (%d).\n", num_patients, actual_patients);
        return -1;
    }

    // Validar tamanho da sequência
    int actual_size = check_sequence_size(input_file);
    if (size_of_sequence != actual_size) {
        printf("Erro: O tamanho da sequência no ficheiro é %d, mas o valor fornecido foi %d.\n", actual_size, size_of_sequence);
        return -1;
    }

    // Verifica se número de processos é válido 
    if (num_processes < 0) {
        printf("Os argumentos devem ser números positivos.\n");
        return -1;
    }

    // Verifica se o modo está correto (fifo ou binary) - faz uma cópia do mode e compara com fifo, se for diferente de 0 significa que são diferentes
    if (strcmp(mode, "fifo") != 0 && strcmp(mode, "binary") != 0) {
        printf("Modo inválido! Use 'fifo' ou 'binary'.\n");
        return -1;
    }

    // No modo fifo, o FIFO é aberto uma única vez, antes de criar os processos filho.
    // Os filhos herdam o descritor, por isso o aggregator só recebe o fim de ficheiro
    // quando todos terminarem. Se cada filho abrisse e fechasse o FIFO por conta própria,
    // o aggregator podia receber o fim de ficheiro antes de todos os dados chegarem.
    int fifo_fd = -1;
    if (strcmp(mode, "fifo") == 0) {
        if (mkfifo(FIFO_PATH, 0666) < 0 && errno != EEXIST) {
            perror("Erro ao criar o FIFO");
            return -1;
        }
        fifo_fd = open(FIFO_PATH, O_WRONLY);  // fica à espera que o aggregator abra o FIFO
        if (fifo_fd < 0) {
            perror("Erro ao abrir o FIFO");
            return -1;
        }
    }

    int failed = 0;

    // Sem otimização -> sem criação de processos filho
    if (num_processes>0) {

        // divide os registos dos pacientes equitativamente pelos vários processos
        int patients_per_process = num_patients / num_processes;
        int remaining_patients = num_patients % num_processes;

        int start = 1; // primeiro processo começa no primeiro paciente

        for (int i = 0; i < num_processes; i++) {

            // se há pacientes extras, o processo recebe um a mais
            int extra;
            if (i < remaining_patients) {
                extra = 1;
            } else {
                extra = 0;
            }

            int end = start + patients_per_process + extra - 1;

            // verificar se está a distribuir corretamente
            // printf("Processo %d: Start = %d, End = %d\n", i, start, end);

            // Cria processo filho
            pid_t pid = fork();
            if (pid < 0) {
                perror("Erro ao criar processo");
                if (fifo_fd >= 0) close(fifo_fd);
                return -1;
            } else if (pid == 0) {
                    if (start > end) {  // quando há mais processos que pacientes, os processos "a mais" não fazem nada
                    _exit(0);
                    }else {
                        // O código de saída indica ao pai se o processamento correu bem
                        int result = process_patients(input_file, start, end, size_of_sequence, mode, fifo_fd);
                        _exit(result == 0 ? 0 : 1);
                    }
                }      
                
                start = end + 1; // O próximo processo começa no paciente seguinte
            }
    

        // Processo pai espera todos os filhos terminarem
        for (int i = 0; i < num_processes; i++) {
            int status;
            wait(&status);
            // verifica se o processo filho terminou normalmente e sem erros
            if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
                printf("Um processo filho terminou com erro.\n");
                failed = 1;
            }
        }
    

    } else {
            // Caso não haja processos filhos
            if (process_patients(input_file, 1, num_patients, size_of_sequence, mode, fifo_fd) < 0) {
                failed = 1;
            }
    }

    if (fifo_fd >= 0) {
        close(fifo_fd);
    }
    if (failed) {
        return -1;
    }

    printf("Processamento dos registos dos pacientes concluído com %d processos filho.\n", num_processes);

    return 0;
}