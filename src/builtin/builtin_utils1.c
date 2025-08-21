/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils1.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmtioui <hmtioui@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 17:40:50 by hmtioui           #+#    #+#             */
/*   Updated: 2025/08/20 17:40:55 by hmtioui          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#include "../../minishell.h"

int	args_count(char **args)
{
	int	count;

	count = 0;
	while (args[count])
		count++;
	return (count);
}

void	cleanup_and_exit(t_cmd **cmds, t_env **env, t_fd *fd, int code)
{
	free_command_list(cmds);
	free_env(env);
	fds_close(fd);
	exit(code);
}

int	ft_is_digit(char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	if (is_min_max_long_long(str))
		return (0);
	while (str[i] && (str[i] == ' ' || str[i] == '\t'))
		i++;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (str[i] == '-' && !str[i + 1])
		return (1);
	if (!str[i] || !ft_isdigit(str[i]))
		return (0);
	while (str[i] && ft_isdigit(str[i]))
		i++;
	while (str[i] && (str[i] == ' ' || str[i] == '\t'))
		i++;
	return (str[i] == '\0');
}

int	handle_exit_args(char **args, t_cmd **cmds, t_env **env, t_fd *fd)
{
	if (!ft_is_digit(args[1]))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(args[1], 2);
		ft_putendl_fd(": numeric argument required", 2);
		cleanup_and_exit(cmds, env, fd, 2);
	}
	if (args_count(args) > 2)
		return (g_exit = 1,
			ft_putendl_fd("minishell: exit: too many arguments", 2), 1);
	return (0);
}

int	update_env_var(char *var, t_env *env, char *env_var_name)
{
	char	*new_var;

	if (ft_strchr(var, '+'))
		return (append_env_value(env, var), free(env_var_name), 1);
	if (ft_strchr(var, '='))
	{
		free(env->value);
		new_var = get_var(var);
		if (new_var)
			env->value = new_var;
	}
	return (free(env_var_name), 1);
}
