/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:50:41 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/01 12:42:31 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/types.h>
# include <sys/wait.h>
# include "libft/libft.h"
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <linux/limits.h>

extern int				g_exit;

typedef struct s_env
{
	char				*value;
	struct s_env		*next;
}	                    t_env;


typedef struct s_cmd
{
	char			**args;
	struct s_cmd	*next;
}					t_cmd;

typedef struct s_fd
{
	int			infd;	
	int			outfd;	
	int			pipfd[2];	
}				t_fd;


int		handle_echo(char *input);
int		cd_handel(char **input);
void	execute_command(char **args);
void	exit_handler(char **input);
void	signal_handle(void);
int		ft_envinit(t_env **env, char **envi);
void	push_env(t_env **head, char *value);
void	ft_shell_lvl(t_env **env);
void	default_env_init(t_env **env); // env -i PATH=/usr/bin ./minishell
void	process_input(char *input, t_cmd **mds, t_env **env);
void	fds_init(t_fd	*fd);
char	**env_to_str(t_env	*env);
int		env_size(t_env *env);

t_cmd	*parce(char *input, t_env **env);
int		ambiguous_redirection(char *input, t_env *env);
int		redirect_errors(char *input);


char	*get_env_value(t_env *env, const char *key);
char	*get_var_name(char *var);

#endif