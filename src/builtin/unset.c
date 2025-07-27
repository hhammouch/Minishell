/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 21:32:07 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/27 11:29:30 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	error_print(char *var, int errn)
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

int	is_valid_var(char *var)
{
	int	i;

	if (!var || var[0] == '\0')
		return (0);
	if (var[0] == '-' && var[1] == '-')
		return (0);
	if (!ft_isalpha(var[0]) && var[0] != '-')
		return (0);
	i = 1;
	while (var[i])
	{
		if (!ft_isalnum(var[i]) && var[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	remove_env_var(char *var, t_env **env)
{
	char	*env_var_name;
	t_env	*prv;
	t_env	*tmp;

	tmp = *env;
	prv = NULL;
	while (tmp)
	{
		env_var_name = get_var_name(tmp->value);
		if (!env_var_name)
			return ;
		if (!ft_strcmp(var, env_var_name))
		{
			free(env_var_name);
			if (prv)
				prv->next = tmp->next;
			else
				*env = tmp->next;
			return (free(tmp->value), free(tmp));
		}
		free(env_var_name);
		prv = tmp;
		tmp = tmp->next;
	}
}

int	my_unset(char **args, t_env **env)
{
	int	i;

	if (!args[1])
		return (0);
	i = 0;
	while (args[i])
	{
		if (args[i][0] == '-' && (args[i][1] == '-' || ft_isalpha(args[i][1])))
		{
			g_exit = error_print(args[i], 2);
			i++;
			continue ;
		}
		if (!is_valid_var(args[i]))
			g_exit = error_print(args[i], 1);
		else
		{
			remove_env_var(args[i], env);
			g_exit = 0;
		}
		i++;
	}
	return (g_exit);
}
