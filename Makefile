NAME        = minishell
FLAGS       = -Wall -Wextra -Werror -g
LR			= -lreadline
SRC         = main.c echo.c cd.c execute_command.c exit.c signals_handle.c src/env/shlvl_env.c \
				src/env/environment.c src/env/env_utils.c src/tools/error_handling.c src/parsing/ambiguous.c \
				src/parsing/parse.c src/parsing/utils.c src/builtin/builyin_utils.c src/builtin/env.c src/parsing/perrors.c \
				src/parsing/tokenizer.c src/tools/linked_list.c  src/tools//mem_free.c  src/parsing/redirection.c \
				src/tools/helper.c src/parsing/par__test.c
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

.PHONY: all clean fclean re test
