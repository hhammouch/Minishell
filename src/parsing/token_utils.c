/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 09:05:24 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/04 09:07:22 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	handle_quoted_value(t_token **type, char *value, t_token *last)
{
	char	*marked_value;

	if (last)
	{
		while (last->next)
			last = last->next;
		if (last->type == TOKEN_HEREDOC)
		{
			marked_value = ft_strjoin("__QUOTED__", value);
			push_back(marked_value, type, TOKEN_WORD);
			free(value);
		}
		else
			push_back(value, type, TOKEN_WORD);
	}
	else
		push_back(value, type, TOKEN_WORD);
}

void	handle_word_splitting(t_token **type, char *value)
{
	char	**words;
	int		w;

	words = ft_split(value, ' ');
	w = 0;
	while (words && words[w])
	{
		push_back(ft_strdup(words[w]), type, TOKEN_WORD);
		w++;
	}
	free_2d_array(words);
	free(value);
}

void	process_word_token(t_token **type, char *input, int *i, t_env **env)
{
	char	*value;
	int		has_quotes;
	t_token	*last;

	last = *type;
	has_quotes = 0;
	value = ft_strdup("");
	while (input[*i] && input[*i] != ' ' && !is_special_char(input, *i))
	{
		if (input[*i] == '\'' || input[*i] == '\"')
			has_quotes = 1;
		word_process(input, i, env, &value);
	}
	if ((value && *value) || has_quotes)
	{
		if (has_quotes)
			handle_quoted_value(type, value, last);
		else
			handle_word_splitting(type, value);
	}
	else
		free(value);
}
