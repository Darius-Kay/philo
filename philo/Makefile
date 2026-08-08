CC=cc
NAME = philo
HEADER = philo.h
DIR	= ./
SRC =	main.c \
		init.c \
		monitor.c \
		mutex_utils.c \
		one_philo.c \
		thread.c \
		time.c \
		utils.c
SRCS = $(addprefix $(DIR), $(SRC))
OBJ_DIR = ./objs/
OBJS = $(SRCS:$(DIR)%.c=$(OBJ_DIR)%.o)
CFLAGS = -Wall -Wextra -Werror -g -I.

.PHONY: all fclean clean re

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) -o $(NAME)

$(OBJ_DIR)%.o: $(DIR)%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) $< -c -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean 
	rm -f $(NAME)

re: fclean all
