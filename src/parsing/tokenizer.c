/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 17:22:58 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/04 13:54:16 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"


void		word_process(char *input, int *i, t_env **env, char **value)
{
	char	*home;
	char	*quote;
	char	*tmp;

	dollar_skip(input, i);
	if (input[*i])
}


void	token_process(t_token **type, char *input, int *i, t_env **env)
{
	t_tk_type	tmp;
	char		*value;
	int			has_quotes;

	has_quotes = 0;
	if (is_special_char(input, *i))
	{
		tmp = get_token_type(input, *i);
		push_back(type, ft_strdup(""), tmp);
	}
	else
	{
		tmp = TOKEN_WORD;
		value = ft_strdup("");
		while (input[*i] && input[*i] != ' ' && !is_special_char(input, *i))
		{
			if (input[*i] == '\'' || input[*i] == '\"')
				has_quotes = 1;
			word_process (input)
		}
		if ((value && *value) || has_quotes)
			push_back(type, value, tmp);
		else
			free(value);
	}
}


