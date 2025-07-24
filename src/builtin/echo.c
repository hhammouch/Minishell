/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 16:40:42 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/23 17:42:17 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"


static void	print_handel(char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (input[i] == '\\' && input[i + 1])
			i++;
		ft_putchar_fd(input[i], STDOUT_FILENO);
		i++;
	}
}

static void	print_args(char **inputs, int flag, int i)
{
	if (!inputs[i])
	{
		if (!flag)
			ft_putchar_fd('\n', STDOUT_FILENO);
		return ;
	}
	while (inputs[i])
	{
		print_handel(inputs[i]);
		if (inputs[i + 1])
			ft_putchar_fd(' ', STDOUT_FILENO);
		else if (!inputs[i + 1] && !flag)
			ft_putchar_fd('\n', STDOUT_FILENO);
		i++;
	}
}

static int is_n(char *arg)
{
	int	i;

	i = 0;
	if (arg[i] != '-')
		return (0);
	i++;
	while (arg[i] == 'n')
		i++;
	return arg[i] == '\0';
	// int	i;

	// i = 0;
	// if (arg[i] != '-')
	// 	return (0);
	// i++;
	// while (arg[i] == 'n' && arg[i])
	// 	i++;
	// if (arg[i] == '\0')
	// 	return (1);
	// return (0);
}

int echo(char **input)
{
	int	i;
	int	flag;

	i = 1;
	flag = 0;
	while (input[i] && is_n(input[i]))
	{
		flag = 1;
		i++;
	}
	print_args(input, flag, i);
	return 0;
}
