/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:50:41 by hhammouc          #+#    #+#             */
/*   Updated: 2025/06/22 13:52:32 by hhammouc         ###   ########.fr       */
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

typedef struct s_env
{
	char				*value;
	struct s_env		*next;
}	                    t_env;

int		handle_echo(char *input);
int		cd_handel(char **input);
void	execute_command(char **args);
void	exit_handler(char **input);
void	signal_handle(void);
int		ft_envinit(t_env **env, char **envi);
void	push_env(t_env **head, char *value);
void	ft_shell_lvl(t_env **env);
void	default_env_init(t_env **env); // env -i PATH=/usr/bin ./minishell

#endif