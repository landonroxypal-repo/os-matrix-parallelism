# We want the GCC C compiler
CC = gcc

# Define final executable name
TARGET1 = matrix
TARGET2 = singlethreadmatrix

# Source files
SRC1 = matrix.c
SRC2 = singlethreadmatrix.c

# Object files
OBJ1 = matrix.o
OBJ2 = singlethreadmatrix.o

# default target helper
all: matrix singlethreadmatrix

matrix: matrix.o
	$(CC) -o matrix matrix.o

singlethreadmatrix: singlethreadmatrix.o
	$(CC) -o singlethreadmatrix singlethreadmatrix.o

%.o: %.c
		$(CC) -c $< -o $@

.INTERMEDIATE: $(OBJ1) $(OBJ2)

.PHONY: clean
clean:
	rm -f *.o $(TARGET1) $(TARGET2)

