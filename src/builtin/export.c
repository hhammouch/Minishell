/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/05 09:13:19 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/26 09:54:34 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_var(char *var)
{
	char	*var_name;
	char	*var_value;
	char	*val;

	var_name = get_var_name(var);
	if (!var_name)
		return (NULL);
	var_value = get_var_value(var);
	if (!var_value)
	{
		var_value = ft_strdup("");
		if (!var_value)
			return (free(var_name), NULL);
	}
	val = var_name;
	var_name = ft_strjoin(val, "=");
	free(val);
	if (!var_name)
		return (free(var_value), NULL);
	val = ft_strjoin(var_name, var_value);
	if (!val)
		return (free(var_name), free(var_value), NULL);
	free(var_name);
	free(var_value);
	return (val);
}

int	is_var_in_env(char *var, t_env *env, char *var_name)
{
	char	*env_var_name;
	char	*new_var;

	if (!var_name)
		return (0);
	while (env)
	{
		env_var_name = get_var_name(env->value);
		if (env_var_name && !ft_strcmp(var_name, env_var_name))
		{
			if (ft_strchr(var, '+'))
				return (append_env_value(env, var), free(env_var_name), 1);
			free(env->value);
			new_var = get_var(var);
			if (new_var)
				env->value = new_var;
			return (free(env_var_name), 1);
		}
		if (env_var_name)
			free(env_var_name);
		env = env->next;
	}
	return (0);
}

int	env_error_print(char *var, int errn)
{
	if (errn == 1)
	{
		ft_putstr_fd("minishell: unset: `", 2);
		ft_putstr_fd(var, 2);
		ft_putendl_fd("`: not a valid identifier", 2);
		return (1);
	}
	ft_putstr_fd("minishell: unset: -", 2);
	ft_putchar_fd(var[1], 2);
	ft_putendl_fd(": invalid option", 2);
	ft_putendl_fd("unset: usage: unset [-f] [-v] [name ...]", 2);
	return (2);
}

void	var_handeler(t_env **env, char *arg)
{
	char	*var;
	char	*var_name;

	var_name = get_var_name(arg);
	if (!is_var_in_env(arg, *env, var_name))
	{
		if (ft_strchr(arg, '='))
		{
			var = get_var(arg);
			if (var)
			{
				push_env(env, var);
				free(var);
			}
		}
		else
			push_env(env, arg);
	}
	if (var_name)
		free(var_name);
}

int	my_export(char **args, t_env **env)
{
	int	i;
	int	had_error;

	had_error = 0;
	i = 1;
	if (!args[1])
		return (print_sorted_env(*env), 0);
	while (args[i])
	{
		if (args[i][0] == '-' && (args[i][1] == '-' || ft_isalpha(args[i][1])))
		{
			env_error_print(args[i], 2);
			had_error = 2;
			i++;
			continue ;
		}
		if (!is_valid_env_var_name(args[i]))
                had_error = env_error_print(args[i], 1);
		else
			var_handeler(env, args[i]);
		i++;
	}
	return (had_error);
}


















