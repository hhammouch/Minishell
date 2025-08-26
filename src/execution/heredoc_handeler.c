/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_handeler.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmtioui <hmtioui@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 09:22:31 by hmtioui           #+#    #+#             */
/*   Updated: 2025/08/26 10:29:07 by hmtioui          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*process_limiter(char *limiter, int *is_quoted)
{
	char	*clean_limiter;

	*is_quoted = 0;
	clean_limiter = limiter;
	if (ft_strnstr(limiter, "__QUOTED__", 10))
	{
		*is_quoted = 1;
		clean_limiter = limiter + 10;
	}
	return (ft_strjoin(clean_limiter, "\n"));
}

int	check_var_expand(char *line, int is_quoted)
{
	int	i;

	if (is_quoted)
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

void	write_heredoc_line(char *line, t_env *env, int is_quoted, int fd)
{
	if (check_var_expand(line, is_quoted))
		expand_variables(env, line, fd);
	else
		ft_putstr_fd(line, fd);
}

void	heredoc_cleanup(char *line, char *new_line, int fd)
{
	if (line)
		free(line);
	get_next_line(-1);
	free(new_line);
	close(fd);
	exit(0);
}
