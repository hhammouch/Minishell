NAME        = minishell
FLAGS       = -Wall -Wextra -Werror -g
LR			= -lreadline
SRC         = main.c echo.c cd.c execute_command.c exit.c signals_handle.c src/env/shlvl_env.c \
				src/env/environment.c
LIBFT       = libft/libft.a

all: $(NAME)

$(NAME): $(LIBFT) $(SRC)
		cc $(FLAGS) $(SRC) $(LIBFT) $(LR) -o $(NAME)

$(LIBFT):
		@make -C libft

clean:
		@make clean -C libft

fclean: clean
		@rm -f $(NAME)
		@make fclean -C libft

re: fclean all

.PHONY: all clean fclean re
