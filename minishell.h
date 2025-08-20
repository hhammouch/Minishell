/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:50:41 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/20 11:55:39 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "gnl/get_next_line.h"
# include "libft/libft.h"
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <linux/limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <termios.h>
# include <unistd.h>
# define FAILURE 1
# define SUCCESS 0

extern int			g_exit;

typedef struct s_env
{
	char			*value;
	struct s_env	*next;
}					t_env;

typedef struct s_cmd
{
	char			**args;
	char			**heredoc;
	char			**outfile;
	char			*cmd_path;
	char			*infile;
	pid_t			pid;
	int				pipe;
	int				append;
	struct s_cmd	*next;
}					t_cmd;

typedef struct s_fd
{
	int				pipfd[2];
	int				infd;
	int				outfd;
}					t_fd;

typedef enum e_tk_type
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDIR_OUT,
	TOKEN_REDIR_IN,
	TOKEN_REDIR_APPEND,
	TOKEN_HEREDOC
}					t_tk_type;

typedef struct s_token
{
	char			*value;
	t_tk_type		type;
	struct s_token	*next;
	struct s_token	*prev;
}					t_token;

int					ft_envinit(t_env **env, char **envi);
void				push_env(t_env **head, char *value);
void				ft_shell_lvl(t_env **env);
void				default_env_init(t_env **env);
void				process_input(char *input, t_cmd **mds, t_env **env);
void				fds_init(t_fd *fd);
char				**env_to_str(t_env *env);
int					env_size(t_env *env);
void				env_sort(char **env_arr);
char				*get_var_value(char *var);
int					print_sorted_env(t_env *env);
int					is_valid_env_var_name(char *var);
void				append_env_value(t_env *env, char *var);

t_cmd				*parce(char *input, t_env **env);
int					ambiguous_redirection(char *input, t_env *env);
int					redirect_errors(char *input);
t_cmd				*input_tokenizer(char *input, t_env **env);
void				token_process(t_token **type, char *input, int *i,
						t_env **env);
int					is_special_char(char *line, int i);
t_tk_type			get_token_type(char *line, int *i);
void				push_back(char *value, t_token **head, t_tk_type type);
void				word_process(char *input, int *i, t_env **env,
						char **value);
void				dollar_skip(char *input, int *i);
char				*alloc_result(char *result, char *tmp);
void				env_var_process(char *input, int *i, t_env **env,
						char **result);
void				token_parse(t_token *tokens, t_cmd **cmds);
t_cmd				*command_init(void);
char				**ft_lockstr(char **arr, char *new_str);
void				cmd_push_back(t_cmd **head, t_cmd *node);
void				env_expand(char *input, int *i, t_env **env, char **result);
void				handle_quoted_value(t_token **type, char *value,
						t_token *last);
void				handle_word_splitting(t_token **type, char *value);
void				process_word_token(t_token **type, char *input, int *i,
						t_env **env);

// execution
void				execut(t_cmd **cmds, t_env **env, char **envi, t_fd *fd);
int					is_builtin(char *cmd);
void				execut_builtin(char **args, t_env **env);
int					set_oldpwd_value(t_env *env, char *current_pwd);
void				print_cd_error(char *path);
int					handle_exit_args(char **args, t_cmd **cmds, t_env **env,
						t_fd *fd);
void				cleanup_and_exit(t_cmd **cmds, t_env **env, t_fd *fd,
						int code);
int					handle_exit_args(char **args, t_cmd **cmds, t_env **env,
						t_fd *fd);
int					args_count(char **args);
int					is_min_max_long_long(char *str);
int					update_env_var(char *var, t_env *env, char *env_var_name);

int					stdout_dup(t_fd *fd, int newfd);
int					stdin_dup(t_fd *fd, int newfd);
void				fds_close(t_fd *fd);

// builtin
int					pwd(void);
int					ft_env(t_env *env);
int					echo(char **input);
void				my_exit(char **args, t_cmd **cmds, t_env **env, t_fd *fd);
int					my_cd(char **args, t_env **env);
int					my_unset(char **args, t_env **env);
int					my_export(char **args, t_env **env);

int					set_executable_paths(char **envi, t_cmd *cmds);

void				function_exit(t_fd *fd, int status);
void				files_handler(t_cmd *cmd, t_fd *fd);
int					check_if_dir(char *cmd);
void				path_error(char *msg, char *cmd);

int					my_heredoc(char *limiter, t_env *env);
int					open_redir(t_cmd *current, t_fd *fd);
void				wait_children(t_cmd *cmds);

void				reset_terminal(void);
void				signals_setup(void);
void				heredoc_signal(int sig);
void				signals_ignore(void);

void				free_token_list(t_token **token_list);
void				free_command_list(t_cmd **list);
void				free_2d_array(char **arr);
void				free_env(t_env **env);
void				free_env_array(char **env_arr);
char				*get_env_value(t_env *env, const char *key);
char				*get_var_name(char *var);
void				handle_word_token(t_token **type, char *value,
						int has_quotes);
void				handle_quoted_token(t_token **type, char *value);
void				skip_quotes(char *input, int *i);

char				*process_limiter(char *limiter, int *is_quoted);
int					check_var_expand(char *line, int is_quoted);
void				write_heredoc_line(char *line, t_env *env, int is_quoted,
						int fd);
void				heredoc_cleanup(char *line, char *new_line, int fd);
int					var_in_line(char *limiter, char *line);
void				expand_variables(t_env *env, char *line, int fd);
void				remove_env_var(char *var, t_env **env);
char				*get_var(char *var);
void				skip_quoted_section(char *input, int *i);
int					check_consecutive_redirects(char *input);

#endif
