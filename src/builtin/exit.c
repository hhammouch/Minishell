/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/15 12:46:25 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/27 11:29:30 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static long long	ft_atoll(const char *str)
{
    long long	result;
    int			sign;
    int			i;

    result = 0;
    sign = 1;
    i = 0;
    while (str[i] && (str[i] == ' ' || str[i] == '\t'))
        i++;
    if (str[i] == '-' || str[i] == '+')
    {
        if (str[i] == '-')
            sign = -1;
        i++;
    }
    while (str[i] && ft_isdigit(str[i]))
    {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    return (result * sign);
}

int	is_long_long(char *str, int sign, int start_idx)
{
	const char	*max_positive;
	const char	*max_negative;
	const char	*max_value;
	int			i;

	i = 0;
	max_positive = "9223372036854775807";
	max_negative = "9223372036854775808";
	if (sign > 0)
		max_value = max_positive;
	else
		max_value = max_negative;
	while (i < 19)
	{
		if (str[start_idx + i] > max_value[i])
			return (1);
		else if (str[start_idx + i] < max_value[i])
			return (0);
		i++;
	}
	return (0);
}

int	is_min_max_long_long(char *str)
{
	int	digit_count;

	int (strat_idx), (i), (sign);
	i = 0;
	digit_count = 0;
	sign = 1;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32 || str[i] == 48)
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	strat_idx = i;
	while (str[i] >= '0' && str[i] <= '9')
	{
		digit_count++;
		i++;
	}
	if (digit_count < 19)
		return (0);
	if (digit_count < 19)
		return (1);
	return (is_long_long(str, sign, strat_idx));
}

int	is_digit(char *str)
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

int	args_count(char **args)
{
	int	count;

	count = 0;
	while (args[count])
		count++;
	return (count);
}

void	my_exit(char **args, t_cmd **cmds, t_env **env, t_fd *fd)
{
	long long	exit_code;

	exit_code = g_exit;
	ft_putendl_fd("exit", 2);
	if (args_count(args) > 1)
	{
		if (!is_digit(args[1]))
		{
			ft_putstr_fd("minishell: exit: ", 2);
			ft_putstr_fd(args[1], 2);
			ft_putendl_fd(": numeric argument required", 2);
			free_command_list(cmds);
			free_env(env);
			fds_close(fd);
			exit(255);
		}
		if (args_count(args) > 2)
			return (g_exit = 1,
				ft_putendl_fd("minishell: exit: too many arguments", 2));
		exit_code = ft_atoll(args[1]);
		exit_code = exit_code % 256;
        if (exit_code < 0)
            exit_code += 256;
	}
	free_command_list(cmds);
	free_env(env);
	fds_close(fd);
	exit((int)exit_code);
}
