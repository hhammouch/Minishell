/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 14:39:30 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/22 16:36:12 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*get_var_name(char *var)
{
	int		i;
	char	*var_name;

	if (!var)
		return (NULL);
	i = 0;
	while (var[i] && !(var[i] == '+' && var[i + 1] == '=') && var[i] != '=')
		i++;
	var_name = (char *)malloc(sizeof(char) * (i + 1));
	if (!var_name)
		return (NULL);
	i = 0;
	while (var[i] && !(var[i] == '+' && var[i + 1] == '=') && var[i] != '=')
	{
		var_name[i] = var[i];
		i++;
	}
	var_name[i] = '\0';
	return (var_name);
}

int	is_builtin(char *cmd)
{
	if (!cmd || !cmd[0])
		return (0);
	return (!ft_strcmp(cmd, "echo") || !ft_strcmp(cmd, "pwd")
		|| !ft_strcmp(cmd, "cd") || !ft_strcmp(cmd, "env")
		|| !ft_strcmp(cmd, "epxort") || !ft_strcmp(cmd, "unset"));
}

void	execut_builtin(char **args, t_env **env)
{
	(void)env;
	if (strcmp(args[0], "pwd") == 0)
		g_exit = pwd();
	else if (strcmp(args[0], "env") == 0)
		g_exit = ft_env(*env);
	else if (strcmp(args[0], "echo") == 0)
		g_exit = echo(args);
}

// int main ()
// {
// 	printf("%s\n", get_var_name("HOME="));
// }