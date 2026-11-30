CC = gcc
CFLAGS = -Wall -g

# The targets
# Linking the final executable
gen_data: gen_data.o functions.o

# Compiling the header  file
functions.o: functions.c functions.h

# Compiling the main file
gen_data.o: gen_data.c functions.h

# Clean object files and executables
clean:
	rm -f *.o gen_data