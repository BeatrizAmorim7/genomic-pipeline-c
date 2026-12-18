#!/bin/bash

GEN_DATA_DIR="./data"

# Número de pacientes e tamanho das sequências
NUM_PATIENTS="100"
SEQ_SIZE="200000"

# Caminho do ficheiro de entrada (definido depois das variáveis que usa)
INPUT_FILE="dna_${SEQ_SIZE}_${NUM_PATIENTS}.txt"

export SEQ_SIZE NUM_PATIENTS

cd $GEN_DATA_DIR
make clean
make
cd -

$GEN_DATA_DIR/gen_data $SEQ_SIZE $NUM_PATIENTS $INPUT_FILE


make clean
make


# Teste 1: Usando modo binário e sem processos (processamento único)
echo "-------------------------------------------------------------------"
echo "Testando com modo binário e sem processos (processamento único)..."
time ./converter $INPUT_FILE $SEQ_SIZE $NUM_PATIENTS 0 "binary"
./aggregator $NUM_PATIENTS "binary"
cat estatisticas.txt
echo "Teste 1 concluído"
echo "-------------------------------------------------------------------"
echo
make clean 
make

# Testes com diferentes números de processos
for PROCESSES in 2 4 8 16 32 64 100
do
    echo "-------------------------------------------------------------------"
    echo "Testando com binário e $PROCESSES processos..."
    time ./converter $INPUT_FILE $SEQ_SIZE $NUM_PATIENTS $PROCESSES "binary"
    ./aggregator $NUM_PATIENTS "binary"
    cat estatisticas.txt
    echo "Teste com $PROCESSES processos concluído"
    echo "-------------------------------------------------------------------"
    echo
    make clean
    make
done


# Teste 2: Usando FIFO e sem processos
echo "-------------------------------------------------------------------"
echo "Testando com FIFO e sem processos..."
time (./aggregator $NUM_PATIENTS "fifo" & ./converter $INPUT_FILE $SEQ_SIZE $NUM_PATIENTS 0 "fifo")
cat estatisticas.txt
echo "Teste 2 concluído"
echo "-------------------------------------------------------------------"
echo
make clean
make

# Teste 3: Usando FIFO e com processos
echo "Testando com FIFO e 4 processos..."
time (./aggregator $NUM_PATIENTS "fifo" & ./converter $INPUT_FILE $SEQ_SIZE $NUM_PATIENTS 4 "fifo")
cat estatisticas.txt
echo "Teste 3 concluído"

make clean

echo "Todos os testes concluídos!"
