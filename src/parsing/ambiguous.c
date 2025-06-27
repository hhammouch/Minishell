/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ambiguous.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 13:01:08 by hhammouc          #+#    #+#             */
/*   Updated: 2025/06/25 08:01:27 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static	int	is_ambiguous(char	*var_value)
{
	int	i;
	int	w_counter;	
	int	in_word;

	if (!var_value || !*var_value)
		return (1);
	i = 0;
	in_word = 0;
	w_counter = 0;
	while (var_value[i])
	{
		if (var_value[i] != ' ' && !in_word)
		{
			in_word = 1;
			w_counter++;
		}
		else if (var_value[i] == ' ')
			in_word = 0;
		i++;
	}
	return (w_counter > 1);
}

static int	has_ambiguous_redirect(char *input, int *i, t_env *env)
{
	int		j;
	char	var[256];
	char	*value;

	(*i)++;
	j = 0;
	while ((ft_isalnum(input[*i]) || input[*i] == '_') && j < 255)
		var[j++] = input[(*i)++];
	var[j] = '\0';
	value = get_env_value(env, var);
	return (is_ambiguous(value));
	
}

int	ambiguous_redirection(char *input, t_env *env)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (input[i] == '<' || input[i] == '>')
		{
			if (input[i] == '>' && input[i + 1] == '>')
				i++;
			i++;
			while (input[i] == ' ')
				i++;
			if (input[i] == '$' && has_ambiguous_redirect(input, &i, env))
				return (1);
		}
		else
			i++;
	}
	return (0);
}
