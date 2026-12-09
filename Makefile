NAME := libasm.a
TEST := test/libasm_test
TEST_BONUS := test/libasm_test_bonus

NASM := nasm
CC := gcc
AR := ar

NASMFLAGS := -f elf64 -F dwarf -g
CFLAGS := -Wall -Wextra -Werror -Itest -g3

SRC_DIR := src
OBJ_DIR := obj
MANDATORY_SRC := ft_strlen ft_strcpy ft_strcmp ft_write ft_read ft_strdup
BONUS_SRC := ft_atoi_base ft_list_push_front ft_list_size ft_list_sort ft_list_remove_if
MANDATORY_OBJ := $(addprefix $(OBJ_DIR)/,$(addsuffix .o,$(MANDATORY_SRC)))
BONUS_OBJ := $(addprefix $(OBJ_DIR)/,$(addsuffix .o,$(BONUS_SRC)))

MANDATORY_TEST_SRC := $(filter-out $(addprefix test/,$(addsuffix .c,$(BONUS_SRC))),$(wildcard test/*.c))
BONUS_TEST_SRC := $(wildcard test/*.c)

.PHONY: all bonus test test_bonus gdb clean fclean re

all: $(MANDATORY_OBJ)
	rm -f $(NAME)
	$(AR) rcs $(NAME) $(MANDATORY_OBJ)

bonus: $(MANDATORY_OBJ) $(BONUS_OBJ)
	rm -f $(NAME)
	$(AR) rcs $(NAME) $(MANDATORY_OBJ) $(BONUS_OBJ)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.asm | $(OBJ_DIR)
	$(NASM) $(NASMFLAGS) $< -o $@

$(OBJ_DIR):
	mkdir -p $@

$(TEST): all $(MANDATORY_TEST_SRC) $(wildcard test/*.h)
	$(CC) $(CFLAGS) $(MANDATORY_TEST_SRC) -L. -lasm -o $@

test: $(TEST)
	./$(TEST)

$(TEST_BONUS): bonus $(BONUS_TEST_SRC) $(wildcard test/*.h)
	$(CC) $(CFLAGS) -DBONUS_TESTS $(BONUS_TEST_SRC) -L. -lasm -o $@

test_bonus: $(TEST_BONUS)
	./$(TEST_BONUS)

gdb: $(TEST)
	gdb ./$(TEST)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME) $(TEST) $(TEST_BONUS)

re: fclean all
