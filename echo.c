/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 16:40:42 by hhammouc          #+#    #+#             */
/*   Updated: 2025/05/22 17:31:27 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minishell.h"

int handle_echo(char *input)
{
	int i;
	int j;
	int no_newline;

	no_newline = 0;
	i = 5;
	j = 0;
	
	if (!input || input[0] == '\0')
		return 1;

	if (ft_strncmp(input, "echo", 4) == 0 && (input[4] == ' ' || input[4] == '\0'))
	{
		

		while (input[i] == ' ')
			i++;
		while (input[i] == '-' && input[i + 1] == 'n')
		{
			int j = i + 2;
			while (input[j] == 'n')
				j++;
			if (input[j] != ' ' && input[j] != '\0')
				break;
			no_newline = 1;
			i = j;
			while (input[i] == ' ')
				i++;
		}
		if (input[i] != '\0')
		{
			char *ptr = (char *)input + i;
			j = 0;
            while (ptr[j])
            {
				if (ptr[j] == ' ')
				{
					write(1, " ", 1); 
					while (ptr[j] == ' ')
						j++;
				}
				else
				{
					write(1, &ptr[j], 1);
					j++;
                }
			}
		}
		if (!no_newline)
			write(1, "\n", 1);

		return (0);
	}
	return (1);
}
