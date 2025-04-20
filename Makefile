CC = gcc
CFLAGS = -Wall -Wextra -Iincludes -g

# Répertoires
SRC_DIR = src
OBJ_DIR = obj
BIN = projet

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

all: $(BIN)

$(BIN): $(OBJS)
$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
@mkdir -p $(OBJ_DIR)
$(CC) $(CFLAGS) -c $< -o $@

clean:
rm -rf $(OBJ_DIR)/*.o

fclean: clean
rm -f $(BIN)

re: fclean all

.PHONY: all clean fclean re