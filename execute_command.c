/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_command.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 11:17:17 by hhammouc          #+#    #+#             */
/*   Updated: 2025/05/26 15:43:45 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void execute_command(char **args)
{
	pid_t	pid;
	int		status;

	if (!args)
		return ;
	pid = fork();
	if (pid < 0)
	{
		perror("fork failed");
		return;
	}
	else if (pid == 0)
	{
		if (execvp(args[0], args) == -1)
		{
			perror("exec failed");
			exit(EXIT_FAILURE);
		}
	}
	else
		waitpid(pid, &status, 0);
}
