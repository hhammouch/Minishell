/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execut_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 13:04:30 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/24 15:24:41 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"


int	open_outfile(t_fd *fd, t_cmd *cmd)
{
	int	i;

	if (fd->outfd >= 0)
		close(fd->outfd);
	fd->outfd = -1;
	i = 0;
	while (cmd->outfile[i])
	{
		if (cmd->append)
			fd->outfd = open(cmd->outfile[i], O_WRONLY | O_CREAT | O_APPEND,
					0644);
		else
			fd->outfd = open(cmd->outfile[i], O_WRONLY | O_CREAT | O_TRUNC,
					0644);
		if (fd->outfd < 0)
		{
			ft_putstr_fd("minishell: ", 2);
			perror(cmd->outfile[i]);
			close(fd->infd);
			return (1);
		}
		if (cmd->outfile[i + 1])
			close(fd->outfd);
		i++;
	}
	return (0);
}

int	open_infile(t_fd *fd, t_cmd *cmd)
{
	if (cmd->infile)
	{
		fd->infd = open(cmd->infile, O_RDONLY);
		if (fd->infd < 0)
		{
			ft_putstr_fd("minishell: ", 2);
			perror(cmd->infile);
			return (FAILURE);
		}
	}
	return (SUCCESS);
}

int	open_redir(t_cmd *current, t_fd *fd)
{
	if (current->infile)
		open_infile(fd, current);
	if (current->outfile && current->outfile[0])
		if (open_outfile(fd, current) == 1)
			return (1);
	if (current->pipe)
		if (pipe(fd->pipfd) == -1)
			return (perror("minishell: pipe"), 1);
	if (current->heredoc && current->heredoc[0])
	{
		if (fd->infd >= 0)
			close(fd->infd);
		fd->infd = open("/tmp/here_doc", O_RDONLY);
		if (fd->infd < 0)
		{
			ft_putstr_fd("minishell: ", 2);
			perror("/tmp/here_doc");
			return (1);
		}
	}
	return (0);
}

int	stdin_dup(t_fd *fd, int newfd)
{
	if (newfd < 0)
		return (1);
	if (dup2(newfd, STDERR_FILENO) == -1)
	{
		perror("minishell: dup2");
		fds_close(fd);
		return (1);
	}
	return (0);
}

int	stdout_dup(t_fd *fd, int newfd)
{
	if (newfd < 0)
		return (1);
	if (dup2(newfd, STDERR_FILENO) == -1)
	{
		perror("minishell: dup2");
		fds_close(fd);
		return (1);
	}
	return (0);
}
