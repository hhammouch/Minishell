/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmtioui <hmtioui@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 14:28:25 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/26 10:09:13 by hmtioui          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	expand_variables(t_env *env, char *line, int fd)
{
	char	*var_value;
	char	*var_name;
	int		i;
	int		start;

	i = 0;
	while (line[i])
	{
		if (line[i] == '$' && line[i + 1] && ft_isalpha(line[i + 1]))
		{
			i++;
			start = i;
			while (line[i] && (ft_isalnum(line[i]) || line[i] == '_'))
				i++;
			var_name = ft_substr(line, start, i - start);
			if (!var_name)
				return ;
			var_value = get_env_value(env, var_name);
			if (var_value)
				ft_putstr_fd(var_value, fd);
			free(var_name);
		}
		else
			ft_putchar_fd(line[i++], fd);
	}
}

int	var_in_line(char *limiter, char *line)
{
	int	i;
	int	lm_len;

	if (!limiter || !line)
		return (0);
	lm_len = ft_strlen(limiter);
	if (lm_len == 0 || lm_len == 1)
		return (0);
	if ((limiter[0] == '\'' && limiter[lm_len - 1] == '\'')
		|| (limiter[0] == '\"' && limiter[lm_len - 1] == '\"'))
		return (0);
	i = 0;
	while (line[i])
	{
		if (line[i] == '$' && line[i + 1] && line[i + 1] != ' '
			&& line[i + 1] != '\n')
			return (1);
		i++;
	}
	return (0);
}

void	heredoc_handeler(char *limiter, t_env *env, int fd)
{
	char	*line;
	char	*new_line;
	int		is_quoted;

	signal(SIGINT, heredoc_signal);
	new_line = process_limiter(limiter, &is_quoted);
	if (!new_line)
		return ;
	while (1)
	{
		ft_putstr_fd("> ", 1);
		line = get_next_line(0);
		if (!line)
		{
			ft_putstr_fd("\n", 1);
			break ;
		}
		if (ft_strcmp(line, new_line) == 0)
			break ;
		write_heredoc_line(line, env, is_quoted, fd);
		free(line);
	}
	heredoc_cleanup(line, new_line, fd);
}

int	my_heredoc(char *limiter, t_env *env)
{
	int	pid;
	int	fd;
	int	status;

	status = 0;
	signal(SIGINT, SIG_IGN);
	if (access("/tmp/here_doc", F_OK) == 0)
		unlink("/tmp/here_doc");
	fd = open("/tmp/here_doc", O_CREAT | O_TRUNC | O_WRONLY, 0644);
	if (fd == -1)
		return (perror("open"), exit(EXIT_FAILURE), FAILURE);
	pid = fork();
	if (pid == -1)
		return (close(fd), perror("fork"), exit(EXIT_FAILURE), 1);
	if (pid == 0)
		heredoc_handeler(limiter, env, fd);
	else
	{
		waitpid(pid, &status, 0);
		status = WEXITSTATUS(status);
	}
	if (status == 1)
		return (close(fd), g_exit = 1, 1);
	return (close(fd), 0);
}
