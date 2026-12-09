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
BONUS_SRC := ft_atoi_base_bonus ft_list_push_front_bonus ft_list_size_bonus ft_list_sort_bonus ft_list_remove_if_bonus
MANDATORY_OBJ := $(addprefix $(OBJ_DIR)/,$(addsuffix .o,$(MANDATORY_SRC)))
BONUS_OBJ := $(addprefix $(OBJ_DIR)/,$(addsuffix .o,$(BONUS_SRC)))
MANDATORY_ARCHIVE := $(OBJ_DIR)/libasm_mandatory.a
BONUS_ARCHIVE := $(OBJ_DIR)/libasm_bonus.a

MANDATORY_TEST_SRC := $(filter-out test/%_bonus.c test/common.c,$(wildcard test/*.c))
BONUS_TEST_SRC := $(wildcard test/*.c)
MANDATORY_TEST_HDR := test/libasm.h test/tests.h
BONUS_TEST_HDR := $(wildcard test/*.h)

.PHONY: all bonus test test_bonus gdb clean fclean re

all: $(NAME)
	@if ! cmp -s $(MANDATORY_ARCHIVE) $(NAME); then cp $(MANDATORY_ARCHIVE) $(NAME); fi

bonus: $(BONUS_ARCHIVE)
	@if ! cmp -s $(BONUS_ARCHIVE) $(NAME); then cp $(BONUS_ARCHIVE) $(NAME); fi

$(NAME): $(MANDATORY_ARCHIVE)
	cp $(MANDATORY_ARCHIVE) $(NAME)

$(MANDATORY_ARCHIVE): $(MANDATORY_OBJ) | $(OBJ_DIR)
	rm -f $@
	$(AR) rcs $@ $(MANDATORY_OBJ)

$(BONUS_ARCHIVE): $(MANDATORY_OBJ) $(BONUS_OBJ) | $(OBJ_DIR)
	rm -f $@
	$(AR) rcs $@ $(MANDATORY_OBJ) $(BONUS_OBJ)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.s | $(OBJ_DIR)
	$(NASM) $(NASMFLAGS) $< -o $@

$(OBJ_DIR):
	mkdir -p $@

$(TEST): $(MANDATORY_TEST_SRC) $(MANDATORY_TEST_HDR) $(NAME) | all
	$(CC) $(CFLAGS) $(MANDATORY_TEST_SRC) -L. -lasm -o $@

test: $(TEST)
	./$(TEST)

$(TEST_BONUS): $(BONUS_ARCHIVE) $(BONUS_TEST_SRC) $(BONUS_TEST_HDR)
	$(CC) $(CFLAGS) -DBONUS_TESTS $(BONUS_TEST_SRC) $(BONUS_ARCHIVE) -o $@

test_bonus: $(TEST_BONUS)
	./$(TEST_BONUS)

gdb: $(TEST)
	gdb ./$(TEST)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME) $(TEST) $(TEST_BONUS)

re: fclean all
