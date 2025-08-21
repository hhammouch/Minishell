/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmtioui <hmtioui@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/20 17:41:04 by hmtioui           #+#    #+#             */
/*   Updated: 2025/08/20 17:41:13 by hmtioui          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	update_pwd(t_env *env)
{
	char	*var_name;
	char	cwd[PATH_MAX];
	char	*pwd;

	if (!getcwd(cwd, sizeof(cwd)))
		return (1);
	while (env)
	{
		var_name = get_var_name(env->value);
		if (!var_name)
			return (1);
		if (ft_strcmp("PWD", var_name) == 0)
		{
			pwd = ft_strjoin("PWD=", cwd);
			free(var_name);
			if (!pwd)
				return (1);
			free(env->value);
			env->value = pwd;
			return (0);
		}
		free(var_name);
		env = env->next;
	}
	return (1);
}

int	update_oldpwd(t_env *env)
{
	char	*var_name;
	char	*current_pwd;
	char	*oldpwd;
	t_env	*start_env;

	current_pwd = get_env_value(env, "PWD");
	if (!current_pwd)
		return (1);
	start_env = env;
	while (env)
	{
		var_name = get_var_name(env->value);
		if (!var_name)
			return (1);
		if (ft_strcmp("OLDPWD", var_name) == 0)
			return (free(var_name), set_oldpwd_value(env, current_pwd));
		free(var_name);
		env = env->next;
	}
	oldpwd = ft_strjoin("OLDPWD=", current_pwd);
	if (!oldpwd)
		return (1);
	push_env(&start_env, oldpwd);
	return (free(oldpwd), 0);
}

int	home_cd(t_env *env)
{
	char	*home;

	home = get_env_value(env, "HOME");
	if (!home || *home == '\0')
		return (ft_putendl_fd("minishell: cd: HOME not set", 2), 1);
	if (update_oldpwd(env) == 1)
		return (1);
	if (chdir(home) == -1)
		return (ft_putendl_fd("minishell: cd: cannot change directory", 2),
			1);
	return (update_pwd(env));
}

int	cd_oldpwd(t_env *env)
{
	char	*oldpwd;
	char	*oldpwd_copy;

	oldpwd = get_env_value(env, "OLDPWD");
	if (!oldpwd || *oldpwd == '\0')
		return (ft_putendl_fd("minishell: cd: OLDPWD not set", 2), 1);
	oldpwd_copy = ft_strdup(oldpwd);
	if (!oldpwd_copy)
		return (1);
	if (chdir(oldpwd_copy) == -1)
	{
		free(oldpwd_copy);
		return (ft_putendl_fd("minishell: cd: cannot change directory", 2), 1);
	}
	ft_putendl_fd(oldpwd_copy, 1);
	free(oldpwd_copy);
	update_oldpwd(env);
	return (update_pwd(env));
}

int	my_cd(char **args, t_env **env)
{
	int	arg_count;

	arg_count = 0;
	while (args[arg_count])
		arg_count++;
	if (arg_count > 2)
		return (ft_putendl_fd("minishell: cd: too many arguments", 2), 1);
	if (args[1] && !args[1][0])
		return (0);
	if (!args[1] || ft_strcmp(args[1], "~") == 0)
		return (home_cd(*env));
	if (ft_strcmp(args[1], "-") == 0)
		return (cd_oldpwd(*env));
	update_oldpwd(*env);
	if (chdir(args[1]) == 0)
		return (update_pwd(*env));
	print_cd_error(args[1]);
	return (1);
}
