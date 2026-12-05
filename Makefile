NAME := libasm.a
TEST := test/libasm_test

NASM := nasm
CC := gcc
AR := ar

NASMFLAGS := -f elf64 -F dwarf -g
CFLAGS := -Wall -Wextra -Werror -Itest -g3

SRC_DIR := src
OBJ_DIR := obj
TEST_SRC := $(wildcard test/*.c)

ASM_SRC := $(wildcard $(SRC_DIR)/*.asm)
C_SRC := $(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.asm,$(OBJ_DIR)/%.o,$(ASM_SRC)) \
	$(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(C_SRC))

.PHONY: all test gdb clean fclean re

all: $(NAME)

$(NAME): $(OBJ)
	$(AR) rcs $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.asm | $(OBJ_DIR)
	$(NASM) $(NASMFLAGS) $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $@

$(TEST): $(TEST_SRC) $(wildcard test/*.h) $(NAME)
	$(CC) $(CFLAGS) $(TEST_SRC) -L. -lasm -o $@

test: $(TEST)
	./$(TEST)

gdb: $(TEST)
	gdb ./$(TEST)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME) $(TEST)

re: fclean all
