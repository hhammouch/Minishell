/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   perrors.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/25 09:31:29 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/21 09:16:38 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Parser Error Handling Module
**
** This module provides comprehensive syntax validation for shell input parsing.
** It performs pre-parsing error detection to catch common shell syntax errors
** before tokenization and command execution.
**
** Key functionalities:
** - Detects unsupported syntax (semicolons, triple pipes)
** - Validates redirection operator syntax (>, <)
** - Extracts and validates redirection target filenames
** - Handles quote-aware parsing to ignore syntax inside quotes
** - Provides detailed error messages for syntax violations
**
** Functions:
** - check_unsupported_syntax(): Detects forbidden shell constructs
** - get_filename(): Extracts filenames from redirection arguments
** - handle_single_redirect(): Processes single redirection operators
** - redirect_errors(): Main validation function for redirection syntax
**
** Note: Only validates single redirections (>, <), ignores double (>>, <<)
*/

#include "../../minishell.h"

int	check_unsupported_syntax(char *input)
{
	int		i;
	char	quote;

	quote = 0;
	i = 0;
	while (input[i])
	{
		if (input[i] == '|' && input[i + 1] == '|' && input[i + 2] == '|')
			return (1);
		if (input[i] == '"' || input[i] == '\'')
		{
			if (quote == 0)
				quote = input[i];
			else if (quote == input[i])
				quote = 0;
		}
		else if (input[i] == ';' && quote == 0)
			return (1);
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
		return (g_exit = 127,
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
		return (g_exit = 127, 1);
	}
	free(filename);
	return (0);
}

int	redirect_errors(char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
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
