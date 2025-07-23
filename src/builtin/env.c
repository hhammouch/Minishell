/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 14:18:44 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/22 15:11:12 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_env_value(t_env *env, const char *key)
{
	char	*var_name;

	while (env)
	{
		var_name = get_var_name(env->value);
		if (ft_strcmp(var_name, key) == 0)
		{
			free(var_name);
			if (env->value)
				return (env->value + ft_strlen(key) + 1);
			else
				break ;
		}
		free(var_name);
		env = env->next;
	}
	return (NULL);
}

int	ft_env(t_env *env)
{
	if (!env)
		return (1);
	while (env)
	{
		if (ft_strchr(env->value, '='))
			ft_putendl_fd(env->value, 1);
		env = env->next;
	}
	return (0);
}
// int main(int argc, char **argv, char **envi)
// {
// 	t_env	*env;

// 	(void)argv;
// 	(void)argc;

// 	ft_envinit(&env, envi);
// 	ft_shell_lvl(&env);
// 	printf("%s\n", get_env_value(env, "HOME"));
// }