/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 17:22:58 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/03 09:59:37 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*quotes_handler(char *input, int *i, t_env **env, char quote)
{
	char	*res;
	int		start;

	res = ft_strdup("");
	start = ++(*i);
	while (input[*i] && input[*i] != quote)
	{
		if (quote == '"' && input[*i] == '$' && (ft_isalnum(input[*i + 1])
				|| input[*i + 1] == '_' || input[*i + 1] == '?'))
		{
			if (*i > start)
				res = alloc_result(res, ft_substr(input, start, *i - start));
			env_expand(input, i, env, &res);
			start = *i;
		}
		else
			(*i)++;
	}
	if (*i > start)
		res = alloc_result(res, ft_substr(input, start, *i - start));
	if (input[*i] == quote)
		(*i)++;
	return (res);
}

static void	char_handle(char c, char **value)
{
	char	str[2];
	char	*tmp;

	str[0] = c;
	str[1] = '\0';
	tmp = *value;
	*value = ft_strjoin(*value, str);
	free(tmp);
}

static void	handle_quotes(char *input, int *i, t_env **env, char **value)
{
	char	*tmp;

	tmp = quotes_handler(input, i, env, input[*i]);
	*value = alloc_result(*value, tmp);
}

void	word_process(char *input, int *i, t_env **env, char **value)
{
	char	*home;

	dollar_skip(input, i);
	if (input[*i] == '"' || input[*i] == '\'')
		handle_quotes(input, i, env, value);
	else if (input[*i] == '\\' && input[*i + 1])
	{
		(*i)++;
		char_handle(input[(*i)++], value);
	}
	else if (input[*i] == '$' && (ft_isalnum(input[*i + 1])
			|| input[*i + 1] == '_' || input[*i + 1] == '?'))
		env_expand(input, i, env, value);
	else if (input[*i] == '~' && (input[*i + 1] == '/' || !input[*i + 1]
			|| input[*i + 1] == ' ') && (*i == 0 || input[*i - 1] == ' '))
	{
		(*i)++;
		home = get_env_value(*env, "HOME");
		if (home)
			*value = alloc_result(*value, ft_strdup(home));
	}
	else
		char_handle(input[(*i)++], value);
}

void	token_process(t_token **type, char *input, int *i, t_env **env)
{
	t_tk_type	tmp;
	t_token		*last;
	char		*value;
	char		**words;
	char 		*marked_value;
	int			has_quotes;
	int			w;

	last = *type;
	has_quotes = 0;
	if (is_special_char(input, *i))
	{
		tmp = get_token_type(input, i);
		push_back(ft_strdup(""), type, tmp);
	}
	else
	{
		tmp = TOKEN_WORD;
		value = ft_strdup("");
		while (input[*i] && input[*i] != ' ' && !is_special_char(input, *i))
		{
			if (input[*i] == '\'' || input[*i] == '\"')
				has_quotes = 1;
			word_process (input, i, env, &value);
		}
		if ((value && *value) || has_quotes)
		{
			if (has_quotes)
			{
				if (last)
				{
					while (last->next)
						last = last->next;
					if (last->type == TOKEN_HEREDOC)
					{
						marked_value = ft_strjoin("__QUOTED__", value);
						push_back(marked_value, type, tmp);
						free(value);
					}
					else
						push_back(value, type, tmp);
				}
				else
					push_back(value, type, tmp);
			}
			else
			{
				words = ft_split(value, ' ');
				w = 0;
				while (words && words[w])
				{
					push_back(ft_strdup(words[w]), type, tmp);
					w++;
				}
				free_2d_array(words);
				free (value);
			}
		}
		else
			free(value);
	}
}
