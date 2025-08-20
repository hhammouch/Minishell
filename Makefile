NAME        = minishell
FLAGS       = -Wall -Wextra -Werror -g #-fsanitize=address -fno-omit-frame-pointer
LR			= -lreadline
SRC         = main.c src/env/shlvl_env.c src/parsing/putils.c src/builtin/builtin_utils1.c src/parsing/token_utils.c \
				src/env/environment.c src/env/env_utils.c src/tools/error_handling.c src/parsing/ambiguous.c \
				src/parsing/parse.c src/parsing/utils.c src/builtin/builtin_utils.c src/builtin/env.c src/parsing/perrors.c \
				src/parsing/tokenizer.c src/tools/linked_list.c  src/tools//mem_free.c  src/parsing/redirection.c \
				src/tools/helper.c src/execution/exec.c src/execution/execut_utils.c src/execution/utils.c \
				src/builtin/pwd.c src/builtin/echo.c src/execution/error.c src/tools/signals.c src/execution/cmd_path.c \
				gnl/get_next_line.c gnl/get_next_line_utils.c src/execution/heredoc.c src/builtin/exit.c src/builtin/cd.c \
				src/builtin/unset.c src/builtin/export.c src/execution/heredoc_handeler.c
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

.PHONY: clean 
