NAME		= alum1

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INC			= -MMD -MP -I inc

SRC_DIR		= src
OBJ_DIR		= obj
SRC			= main.c io.c parse.c display.c ai.c
OBJ			= $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))
HEADER		= inc/alcu.h

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADER) | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re
