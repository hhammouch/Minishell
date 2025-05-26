/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:50:41 by hhammouc          #+#    #+#             */
/*   Updated: 2025/05/26 18:18:12 by hhammouc         ###   ########.fr       */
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
#include <readline/history.h>
# include <signal.h>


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

#endif