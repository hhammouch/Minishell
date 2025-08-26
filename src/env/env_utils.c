/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmtioui <hmtioui@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 09:01:59 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/26 10:28:23 by hmtioui          ###   ########.fr       */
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
			while (i > 0)
				free(str[--i]);
			free(str);
			return (NULL);
		}
		env = env->next;
		i++;
	}
	str[i] = NULL;
	return (str);
}

void	env_sort(char **env_arr)
{
	int		i;
	int		j;
	char	*tmp;

	if (!env_arr)
		return ;
	i = 0;
	while (env_arr[i])
	{
		j = 0;
		while (env_arr[j + 1])
		{
			if (ft_strcmp(env_arr[j], env_arr[j + 1]) > 0)
			{
				tmp = env_arr[j];
				env_arr[j] = env_arr[j + 1];
				env_arr[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

char	*get_var_value(char *var)
{
	int	start;
	int	i;

	if (!var)
		return (NULL);
	i = 0;
	while (var[i] && var[i] != '=')
		i++;
	if (!var[i] || !var[++i])
		return (NULL);
	start = i;
	while (var[i])
		i++;
	return (ft_substr(var, start, i - start));
}

int	is_valid_env_var_name(char *var)
{
	int		i;
	char	*var_name;

	if (!var || var[0] == '\0')
		return (0);
	var_name = get_var_name(var);
	if (!var_name || var_name[0] == '\0')
		return (free(var_name), 0);
	if (var_name[0] == '-' && var_name[1] == '-')
		return (free(var_name), 0);
	if (!ft_isalpha(var_name[0]) && var_name[0] != '_')
		return (free(var_name), 0);
	i = 1;
	while (var_name[i])
	{
		if (!ft_isalnum(var_name[i]) && var_name[i] != '_')
			return (free(var_name), 0);
		i++;
	}
	return (free(var_name), 1);
}
