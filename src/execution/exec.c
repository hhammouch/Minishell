/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:37:15 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/22 13:52:17 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	execut_built(t_cmd *current, t_env **env, t_fd *fd)
{
	int	stdin_copy;	
	int	stdout_copy;

	if (current->infile && fd->infd == -1)
		return (g_exit = 1, 1);
	stdin_copy = dup(STDIN_FILENO);
	stdout_copy = dup(STDOUT_FILENO);
	if (current->outfile)
		if (stdout_dup(fd, fd->outfd) == 1)
			return (g_exit = 1, 1);
	execut_builtin(current->args, env);
	if (stdin_dup(fd, stdin_copy) == 1)
		return (g_exit = 1, 1);
	if (stdout_dup(fd, stdout_copy) == 1)
		return (g_exit = 1, 1);
	close(stdin_copy);
	close(stdout_copy);
	if (fd->infd != STDERR_FILENO)
		close(fd->infd);
	if (fd->outfd != STDERR_FILENO)
		close(fd->outfd);
	return (0);
}

void	execut(t_cmd **cmds, t_env **env, char **envi, t_fd *fd)
{
	t_cmd	*current;
	int		pip;
	(void)fd;
	(void)env;
	(void)envi;

	current = *cmds;
	pip = 0;
	while (current)
	{
		if (current->args && is_builtin(current->args[0]) && !current->pipe)
			execut_built(current, env, fd);
		current = current->next;
	}
}
