/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:50:28 by hhammouc          #+#    #+#             */
/*   Updated: 2025/05/02 20:33:43 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int main(int argc, char **argv)
{
	(void)argv;
	(void)argc;
	char *input;
	
	while(1)
	{
		input = readline("Minishell>$ ");
		if (!input)
            break;
		if (!strcmp(input, "exit"))
            return(free(input),0);
		else if (!ft_strncmp(input, "echo ", 5))
			printf("%s\n",input + 5);
	free(input);
	}
	return (0);
}
