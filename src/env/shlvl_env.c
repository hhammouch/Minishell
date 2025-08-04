/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shlvl_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 16:50:28 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/04 09:01:53 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	free_env_array(char **env_arr)
{
	int	i;

	if (!env_arr)
		return ;
	i = 0;
	while (env_arr[i])
	{
		free(env_arr[i]);
		i++;
	}
	free(env_arr);
}

void	default_env_init(t_env **env)
{
	char	*pwd;
	char	cwd[PATH_MAX];

	if (!env)
		return ;
	if (getcwd(cwd, sizeof(cwd)))
	{
		pwd = ft_strjoin("PWD=", cwd);
		if (pwd)
		{
			push_env(env, pwd);
			free(pwd);
		}
	}
	push_env(env, "SHLVL=1");
	push_env(env, "_=/usr/bin/env");
}

static char	*create_shlvl_value(char *current_value)
{
	int		shlvl;
	char	*shlvl_str;
	char	*new_value;

	shlvl = ft_atoi(current_value + 6) + 1;
	if (shlvl > 1000)
		shlvl = 1;
	if (shlvl < 0)
		shlvl = 0;
	shlvl_str = ft_itoa(shlvl);
	if (!shlvl_str)
		return (NULL);
	new_value = ft_strjoin("SHLVL=", shlvl_str);
	free(shlvl_str);
	return (new_value);
}

void	ft_shell_lvl(t_env **env)
{
	char	*new_value;
	t_env	*current;

	if (!env || !*env)
		return (default_env_init(env));
	current = *env;
	while (current && ft_strncmp(current->value, "SHLVL=", 6) != 0)
		current = current->next;
	if (!current)
		return (default_env_init(env));
	new_value = create_shlvl_value(current->value);
	if (!new_value)
		return ;
	free(current->value);
	current->value = new_value;
}
