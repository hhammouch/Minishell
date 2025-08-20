/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   putils.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 15:46:11 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/20 11:56:46 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	handle_quoted_token(t_token **type, char *value)
{
	t_token	*last;
	char	*marked_value;

	last = *type;
	if (last)
	{
		while (last->next)
			last = last->next;
		if (last->type == TOKEN_HEREDOC)
		{
			marked_value = ft_strjoin("__QUOTED__", value);
			push_back(marked_value, type, TOKEN_WORD);
			free(value);
			return ;
		}
	}
	push_back(value, type, TOKEN_WORD);
}

void	handle_word_token(t_token **type, char *value, int has_quotes)
{
	char	**words;
	int		w;

	if (has_quotes)
		handle_quoted_token(type, value);
	else
	{
		words = ft_split(value, ' ');
		w = 0;
		while (words && words[w])
			push_back(ft_strdup(words[w++]), type, TOKEN_WORD);
		free_2d_array(words);
		free(value);
	}
}

void	skip_quotes(char *input, int *i)
{
	char	quote_char;

	quote_char = input[*i];
	(*i)++;
	while (input[*i] && input[*i] != quote_char)
		(*i)++;
	if (input[*i] == quote_char)
		(*i)++;
}

int	check_consecutive_redirects(char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (input[i] == '\'' || input[i] == '"')
		{
			skip_quoted_section(input, &i);
			continue ;
		}
		if (input[i] == '>' && input[i + 1] == '>' && input[i + 2] == '>')
			return (g_exit = 2,
				ft_putendl_fd("syntax error near unexpected token `>'", 2), 1);
		if (input[i] == '>' && input[i + 1] == '>' && input[i + 2] == '<')
			return (g_exit = 2,
				ft_putendl_fd("syntax error near unexpected token `<'", 2), 1);
		if (input[i] == '<' && input[i + 1] == '<' && input[i + 2] == '>')
			return (g_exit = 2,
				ft_putendl_fd("syntax error near unexpected token `>'", 2), 1);
		if (input[i] == '<' && input[i + 1] == '<' && input[i + 2] == '<')
			return (g_exit = 2,
				ft_putendl_fd("syntax error near unexpected token `<'", 2), 1);
		i++;
	}
	return (0);
}
