/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 09:01:59 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/16 12:14:12 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	env_size(t_env *env)
{
	int	size;

	size = 0;
	while (env)
	{
		size++;
		env = env->next;
	}
	return (size);
}

char	**env_to_str(t_env	*env)
{
	char	**str;
	int		i;

	i = 0;
	str = (char **)malloc(sizeof(char *) * (env_size(env) + 1));
	if (!str)
		return (NULL);
	while (env)
	{
		str[i] = ft_strdup(env->value);
		if (!str[i])
		{
			while (i++)
				free(str[i]);
			free(str);
			return (NULL);
		}
		env = env->next;
		i++;
	}
	str[i] = NULL;
	return (str);
}
