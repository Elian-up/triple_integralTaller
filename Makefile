CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c99 -Iinclude
LDFLAGS = -lm

SRC_DIR = src
OBJ_DIR = obj

SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/integracion.c $(SRC_DIR)/densidades.c
OBJS = $(OBJ_DIR)/main.o $(OBJ_DIR)/integracion.o $(OBJ_DIR)/densidades.o
TARGET = triple_integral

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

check:
	$(CC) $(CFLAGS) -fsyntax-only $(SRCS)
	@echo "Sintaxis verificada correctamente."

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

help:
	@echo "Comandos disponibles:"
	@echo "  make       - Compila el proyecto y genera ./$(TARGET)"
	@echo "  make run   - Compila y ejecuta el programa"
	@echo "  make check - Verifica la sintaxis del codigo fuente sin compilar"
	@echo "  make clean - Elimina los archivos objeto y el ejecutable"
	@echo "  make help  - Muestra esta ayuda"

.PHONY: all run check clean help
