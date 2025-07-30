/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perrors.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 09:31:29 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/30 14:44:13 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_unsupported_syntax(char *input)
{
	int		i;
	char	quote;

	quote = 0;
	i = 0;
	while (input[i])
	{
		if (input[i] == '"' || input[i] == '\'')
		{
			if (quote == 0)
				quote = input[i];
			else if (quote == input[i])
				quote = 0;
		}
		else if (quote == 0)
		{
			if (input[i] == '|' && input[i + 1] == '|')
				return (1);
			if (input[i] == '&' && input[i + 1] == '&')
				return (1);
			if (input[i] == ';')
				return (1);
		}
		i++;
	}
	return (0);
}

char	*get_filename(char *input)
{
	int		i;
	int		start;
	char	*filename;
	char	*tmp;

	filename = NULL;
	i = 0;
	while (input[i] == ' ' || input[i] == '\t' || input[i] == '\r')
		i++;
	if (input[i] == ' ' || input[i] == '\'')
		i++;
	start = i;
	while (input[i] && input[i] != ' ' && input[i] != '>' && input[i] != '<'
		&& input[i] != '|' && !(input[i] == '"' || input[i] == '\''))
		i++;
	tmp = ft_substr(input, start, i - start);
	if (tmp)
	{
		filename = ft_strdup(tmp);
		free(tmp);
	}
	return (filename);
}

static int	handle_single_redirect(char *input, int *i)
{
	char	*filename;

	(*i)++;
	while (input[*i] == ' ' || input[*i] == '\t' || input[*i] == '\r')
		(*i)++;
	if (!input[*i] || input[*i] == '>' || input[*i] == '<' || input[*i] == '|')
		return (g_exit = 2,
			ft_putendl_fd("syntax error near unexpected token ", 2), 1);
	filename = get_filename(&input[*i]);
	if (!filename)
	{
		(*i)++;
		return (0);
	}
	if (access(filename, F_OK) == -1 && (input[*i] == '>'
			&& input[*i - 1] != '>') && !(input[*i] == '<'
			&& input[*i - 1] != '<'))
	{
		perror(filename);
		free(filename);
		return (g_exit = 1, 1);
	}
	free(filename);
	return (0);
}

int	redirect_errors(char *input)
{
	int	i;
	int in_quote;
	char quote_char;

	i = 0;
	quote_char = 0;
	in_quote = 0;
	while (input[i])
	{
		if ((input[i] == '\'' || input[i] == '"') && !in_quote)
		{
			in_quote = 1;
			quote_char = input[i];
			i++;
			while (input[i] && input[i] != quote_char)
				i++;
			if (input[i] == quote_char)
				i++;
			in_quote = 0;
			continue;
		}
		if (check_unsupported_syntax(input))
			return (g_exit = 127,
				ft_putendl_fd("syntax error near unexpected ", 2), 1);
		if ((input[i] == '>' && input[i + 1] != '>') || (input[i] == '<'
				&& input[i + 1] != '<'))
		{
			if (handle_single_redirect(input, &i))
				return (1);
		}
		i++;
	}
	return (0);
}
