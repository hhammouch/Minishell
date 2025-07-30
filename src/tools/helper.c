/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 10:22:31 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/30 13:24:58 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	dollar_skip(char *input, int *i)
{
	if ((input[*i] == '$' && input[*i + 1] == '"')
		|| (input[*i] == '$' && input[*i + 1] == '\''))
		(*i)++;
}

char	*env_trim(char *s1)
{
	if (ft_strlen(s1) == 0)
		return (ft_strdup(""));
	return (ft_strdup(s1));
}

void	env_var_process(char *input, int *i, t_env **env, char **result)
{
	char	*tmp;
	char	*var;
	int		j;
	char	*res;

	j = *i;
	while (input[*i] && (ft_isalnum(input[*i]) || input[*i] == '_'))
		(*i)++;
	if (*i > j)
	{
		tmp = ft_substr(input, j, *i - j);
		if (tmp)
		{
			var = get_env_value(*env, tmp);
			if (var)
			{
				res = env_trim(var);
				if (res)
					*result = alloc_result(*result, res);
			}
			else
				*result = alloc_result(*result, ft_strdup(""));
			free(tmp);
		}
	}
}
