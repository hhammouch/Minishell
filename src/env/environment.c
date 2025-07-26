/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 13:50:28 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/26 09:52:33 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	push_env(t_env **head, char *value)
{
	t_env	*node;
	t_env	*tmp;

	if (!head || !value)
		return ;
	node = malloc(sizeof(t_env));
	if (!node)
		return ;
	node->value = ft_strdup(value);
	if (!node->value)
	{
		free(node);
		return ;
	}
	node->next = NULL;
	if (!*head)
		*head = node;
	else
	{
		tmp = *head;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = node;
	}
}


void	print_value(char *var_name, char *var_value)
{
	ft_putstr_fd("declare -x ", 1);
	ft_putstr_fd(var_name, 1);
	if (var_value && ft_strcmp(var_name, "OLDPWD") != 0)
	{
		ft_putstr_fd("=\"", 1);
		ft_putstr_fd(var_value, 1);
		ft_putchar_fd('\"', 1);
	}
	ft_putchar_fd('\n', 1);
}

int	print_sorted_env(t_env *env)
{
	char	**env_arr;
	int		i;
	char	*var_name;
	char	*var_value;

	env_arr = env_to_str(env);
	i = 0;
	if (!env_arr)
		return (1);
	env_sort(env_arr);
	while (env_arr[i])
	{
		var_name = get_var_name(env_arr[i]);
		var_value = get_var_value(env_arr[i]);
		if (var_name)
		{
			print_value(var_name, var_value);
			free(var_name);
			free(var_value);
		}
		i++;
	}
	free_2d_array(env_arr);
	return (0);
}

int	ft_envinit(t_env **env, char **envi)
{
	int	i;

	i = 0;
	if (!env || !envi)
		return (0);
	*env = NULL;
	while (envi[i])
		push_env(env, envi[i++]);
	return (1);
}

void	append_env_value(t_env *env, char *var)
{
	char	*new_var;
	char	*var_value;

	var_value = get_var_value(var);
	if (!var_value)
		return ;
	new_var = ft_strjoin(env->value, var_value);
	if (!new_var)
		return (free(var_value));
	free(env->value);
	free(var_value);
	env->value = new_var;
}
