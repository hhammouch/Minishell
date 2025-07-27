/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 12:03:32 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/27 11:29:30 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	function_exit(t_fd *fd, int status)
{
	fds_close(fd);
	g_exit = status;
	exit(g_exit);
}

void	files_handler(t_cmd *cmd, t_fd *fd)
{
	if (fd->infd >= 0)
	{
		if (stdin_dup(fd, fd->infd) == 1)
			function_exit(fd, 1);
	}
	if ((cmd->heredoc || cmd->infile) && fd->infd == -1)
		function_exit(fd, 1);
	if (cmd->outfile)
	{
		if (stdout_dup(fd, fd->outfd) == 1)
			function_exit(fd, 1);
	}
	else if (cmd->pipe)
		if (stdout_dup(fd, fd->pipfd[1]) == 1)
			function_exit(fd, 1);
}

void	path_error(char *msg, char *cmd)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(cmd, STDERR_FILENO);
	ft_putstr_fd(msg, STDERR_FILENO);
}

int	check_if_dir(char *cmd)
{
	DIR	*dir;

	dir = opendir(cmd);
	if (ft_strcmp(cmd, ".") == 0)
	{
		ft_putstr_fd("minishell: .: filename argument required\n",
			STDERR_FILENO);
		ft_putstr_fd(".: usage: . filename [arguments]\n", STDERR_FILENO);
		return (closedir(dir), exit(2), 1);
	}
	else if (dir && (ft_strchr(cmd, '/')))
		return (closedir(dir), path_error(": is a directory\n", cmd),
			exit(126), 1);
	else if (dir)
		closedir(dir);
	else if ((ft_strchr(cmd, '/')) && access(cmd, F_OK) == -1)
	{
		path_error(": No such file or directory\n", cmd);
		return (exit(127), 1);
	}
	else if ((ft_strchr(cmd, '/')) && access(cmd, X_OK) == -1)
		return (path_error(": Permission denied\n", cmd), exit(126), 1);
	return (0);
}
