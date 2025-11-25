NAME = pipex
SRCS = main.c pipex_utils.c
OBJS = $(SRCS:%.c=%.o)
CC = cc
LIBFT = ./libft/libft.a

CFLAGS = -Wall -Wextra -Werror -g

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
	@make -sC libft

clean:
	@make clean -sC libft
	@rm -f $(OBJS)

fclean: clean
	@make fclean -sC libft
	@rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re