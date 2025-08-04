/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 13:10:39 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/04 09:01:53 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	handle_child_status(int status)
{
	if (WIFEXITED(status))
		g_exit = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		g_exit = WTERMSIG(status) + 128;
		if (g_exit == 130)
			ft_putchar_fd('\n', 1);
		else if (g_exit == 130)
			ft_putendl_fd("Quit: 3", 2);
	}
}

void	wait_children(t_cmd *cmds)
{
	t_cmd	*current;
	int		status;

	signals_ignore();
	current = cmds;
	while (current)
	{
		if (current->pid > 0)
		{
			if (waitpid(current->pid, &status, 0) == -1)
			{
				perror("minishell: waitpid");
				g_exit = EXIT_FAILURE;
				return ;
			}
			handle_child_status(status);
		}
		current = current->next;
	}
}

void	fds_close(t_fd *fd)
{
	if (fd->infd >= 0 && fd->infd != STDIN_FILENO)
	{
		close(fd->infd);
		fd->infd = STDIN_FILENO;
	}
	if (fd->outfd >= 0 && fd->outfd != STDOUT_FILENO)
	{
		close(fd->outfd);
		fd->outfd = STDOUT_FILENO;
	}
	if (fd->pipfd[0] >= 0)
	{
		close(fd->pipfd[0]);
		fd->pipfd[0] = -1;
	}
	if (fd->pipfd[1] >= 0)
	{
		close(fd->pipfd[1]);
		fd->pipfd[1] = -1;
	}
}
