# Nome do executável
TARGET = simulador_atendimento

# Diretórios de código e cabeçalhos
SRC_DIR = src
INCLUDE_DIR = include

# Compilador e flags de compilação
CC = gcc
CFLAGS = -Wall -I$(INCLUDE_DIR)

# Arquivos de código-fonte
SRCS = $(wildcard $(SRC_DIR)/*.c)

# Arquivos objeto que serão gerados
OBJS = $(SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)