/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 14:28:25 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/24 15:31:03 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"


static void	expand_variables(t_env *env, char *line, int fd)
{
	char	*var_value;
	char	*var_name;

	int	i, (j);
	i = 0;
	while (line[i])
	{
		if (line[i] == '$' && line[i + 1] && ft_isalpha(line[i + 1]))
		{
			i++;
			j = 0;
			var_name = malloc(sizeof(char) * (ft_strlen(line) + 1));
			if (!var_name)
				return ;
			while (line[i] && (ft_isalnum(line[i]) || line[i] == '_'))
				var_name[j++] = line[i++];
			var_name[j] = '\0';
			var_value = get_env_value(env, var_name);
			if (var_value)
				ft_putstr_fd(var_value, fd);
			free(var_name);
		}
		else
			ft_putchar_fd(line[i++], fd);
	}
}

static int	var_in_line(char *limiter, char *line)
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

	signal(SIGINT, heredoc_signal);
	new_line = ft_strjoin(limiter, "\n");
	if (!new_line)
		return ;
	while (1)
	{
		ft_putstr_fd("> ", 1);
		line = get_next_line(0);
		if (!line || ft_strcmp(line, new_line) == 0)
			break ;
		if (var_in_line(new_line, line))
			expand_variables(env, line, fd);
		else
			ft_putstr_fd(line, fd);
		free(line);
	}
	if (line)
		free(line);
	get_next_line(-1);
	free(new_line);
	close(fd);
	exit(0);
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