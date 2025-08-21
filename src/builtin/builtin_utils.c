/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmtioui <hmtioui@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 17:40:26 by hmtioui           #+#    #+#             */
/*   Updated: 2025/08/20 17:40:34 by hmtioui          ###   ########.fr       */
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

int	set_oldpwd_value(t_env *env, char *current_pwd)
{
	char	*oldpwd;

	oldpwd = ft_strjoin("OLDPWD=", current_pwd);
	if (!oldpwd)
		return (1);
	free(env->value);
	env->value = oldpwd;
	return (0);
}

void	print_cd_error(char *path)
{
	ft_putstr_fd("minishell: cd ", 2);
	ft_putstr_fd(path, 2);
	if (errno == ENAMETOOLONG)
		ft_putendl_fd(": File name too long", 2);
	else if (errno == ENOTDIR)
		ft_putendl_fd(": Not a directory", 2);
	else if (errno == EACCES)
		ft_putendl_fd(": Permission denied", 2);
	else
		ft_putendl_fd(": No such file or directory", 2);
}

// int main ()
// {
// 	printf("%s\n", get_var_name("HOME="));
// }