CC = gcc
CFLAGS = -Wall -g

all: converter aggregator

converter: main_c.o converter.o converter_functions.o

converter.o: converter.c converter.h

converter_functions.o: converter_functions.c converter.h

main_c.o: main_c.c converter.h



aggregator: main_a.o aggregator.o aggregator_functions.o

aggregator.o: aggregator.c aggregator.h

aggregator_functions.o: aggregator_functions.c aggregator.h

main_a.o: main_a.c aggregator.h


clean:
	rm -f *.o converter aggregator estatisticas.txt patient_*.bin
