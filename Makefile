# Compilateur et options
CC = gcc
CFLAGS = -Wall -Wextra -Iincludes -g

# Répertoires
SRC_DIR = src
OBJ_DIR = obj
BIN = projet
DATA = data/test-victoire.dta

# Fichiers source et objets
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Cible par défaut : compile et exécute
all: run

# Création de l'exécutable
$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compilation des .c en .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Exécution du programme après compilation
run: $(BIN)
	./$(BIN) $(DATA)

# Nettoyage des fichiers objets
clean:
	rm -rf $(OBJ_DIR)/*.o

# Nettoyage complet
fclean: clean
	rm -f $(BIN)

# Recompilation complète
re: fclean all

.PHONY: all clean fclean re run
