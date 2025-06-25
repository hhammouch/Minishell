/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builyin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 14:39:30 by hhammouc          #+#    #+#             */
/*   Updated: 2025/06/24 15:14:59 by hhammouc         ###   ########.fr       */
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

// int main ()
// {
// 	printf("%s\n", get_var_name("HOME="));
// }