/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:37:15 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/09 19:37:07 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	child_process(t_cmd *cmd, t_fd *fd, t_env **env, char **envi)
{
	files_handler(cmd, fd);
	check_if_dir(cmd->args[0]);
	if (is_builtin(cmd->args[0]))
	{
		execut_builtin(cmd->args, env);
		function_exit(fd, g_exit);
	}
	if (!cmd->cmd_path || !ft_strcmp(cmd->args[0], ".."))
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(cmd->args[0], 2);
		ft_putendl_fd(": command not found", 2);
		function_exit(fd, 127);
	}
	if (fd->pipfd[0] >= 0)
		close(fd->pipfd[0]);
	reset_terminal();
	execve(cmd->cmd_path, cmd->args, envi);
	perror("minishell: execve");
	function_exit(fd, 1);
}

static int	incmd_execut(t_fd *fd, t_cmd *cmds, t_env **env, char **envi)
{
	cmds->pid = fork();
	if (cmds->pid < 0)
	{
		perror("minishell: fork");
		return (fds_close(fd), 1);
	}
	if (cmds->pid == 0)
		child_process(cmds, fd, env, envi);
	else
	{
		if (fd->pipfd[1] >= 0)
			close(fd->pipfd[1]);
		if (fd->infd != STDIN_FILENO && fd->infd >= 0)
			close(fd->infd);
		if (!cmds->next || cmds->next->infile || cmds->next->heredoc)
		{
			if (fd->pipfd[0] >= 0)
				close(fd->pipfd[0]);
		}
		else
			fd->infd = fd->pipfd[0];
	}
	return (0);
}

static int	execut_built(t_cmd *current, t_env **env, t_fd *fd)
{
	int	stdin_copy;	
	int	stdout_copy;

	if (current->infile && fd->infd == -1)
		return (g_exit = 1, 1);
	stdin_copy = dup(0);
	stdout_copy = dup(1);
	if (current->outfile)
		if (stdout_dup(fd, fd->outfd) == 1)
			return (g_exit = 1, 1);
	execut_builtin(current->args, env);
	if (stdin_dup(fd, stdin_copy) == 1)
		return (g_exit = 1, 1);
	if (stdout_dup(fd, stdout_copy) == 1)
		return (g_exit = 1, 1);
	if (stdin_copy >= 0)
		close(stdin_copy);
	if (stdout_copy >= 0)
		close(stdout_copy);
	if (fd->infd != STDIN_FILENO && fd->infd >= 0)
		close(fd->infd);
	if (fd->outfd != STDOUT_FILENO && fd->outfd >= 0)
		close(fd->outfd);
	return (0);
}

int	cmd_handler(t_cmd *current, t_env **env, int *prv_pip, t_fd *fd)
{
	int	i;

	i = 0;
	if (current->pipe)
		*prv_pip = 1;
	if (current->heredoc && current->heredoc[i])
	{
		while (current->heredoc[i])
		{
			if (my_heredoc(current->heredoc[i], *env) == 1)
				return (signals_setup(), g_exit = 1, 1);
			i++;
		}
		signals_setup();
	}
	if (open_redir(current, fd) != 0)
		return (1);
	if (!current->args)
		fds_close(fd);
	return (0);
}

void	execut(t_cmd **cmds, t_env **env, char **envi, t_fd *fd)
{
	t_cmd	*current;
	int		prv_pip;

	current = *cmds;
	prv_pip = 0;
	set_executable_paths(envi, *cmds);
	while (current)
	{
		if (cmd_handler(current, env, &prv_pip, fd) == 1)
			break ;
		if (current->args && is_builtin(current->args[0]) && !current->pipe
			&& !prv_pip)
			execut_built(current, env, fd);
		else if (current->args && !ft_strcmp(current->args[0], "exit"))
		{
			if (!current->pipe && !prv_pip)
				my_exit(current->args, cmds, env, fd);
		}
		else if (current->args && current->args[0])
			if (incmd_execut(fd, current, env, envi) == 1)
				break ;
		current = current->next;
	}
	wait_children(*cmds);
	signals_setup();
}
