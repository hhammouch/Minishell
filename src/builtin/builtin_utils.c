/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 14:39:30 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/26 10:00:27 by hhammouc         ###   ########.fr       */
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
		|| !ft_strcmp(cmd, "export") || !ft_strcmp(cmd, "unset"));
}

void	execut_builtin(char **args, t_env **env)
{
	if (ft_strcmp(args[0], "pwd") == 0)
		g_exit = pwd();
	else if (ft_strcmp(args[0], "env") == 0)
		g_exit = ft_env(*env);
	else if (ft_strcmp(args[0], "echo") == 0)
		g_exit = echo(args);
	else if (ft_strcmp(args[0], "cd") == 0)
		g_exit = my_cd(args, env);
	else if (ft_strcmp(args[0], "unset") == 0)
		g_exit = my_unset(args, env);
	else if (ft_strcmp(args[0], "export") == 0)
		g_exit = my_export(args, env);

}

// int main ()
// {
// 	printf("%s\n", get_var_name("HOME="));
// }