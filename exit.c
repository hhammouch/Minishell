/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 15:27:14 by hhammouc          #+#    #+#             */
/*   Updated: 2025/05/26 15:49:33 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_num(char *str)
{
	int	i;

	if (!str)
		return (1);
	i = 0;
	while (str[i])
	{
		if(!ft_isdigit(str[i]))
			return (1);
		i++;
	}
	return (0);

}

void	exit_handler(char **input)
{
	if (!input[1])
		exit(0);
	if(is_num(input[1]))
	{
		printf("exit: %s: numeric argument required\n", input[1]);
		exit(2);
	}
	else
		exit(0);
}