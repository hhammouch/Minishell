/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:50:28 by hhammouc          #+#    #+#             */
/*   Updated: 2025/05/22 14:41:47 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"


int main(int argc, char **argv)
{
	(void)argv;
	(void)argc;
	char *input;
	char *cwd;
	//const char *name = "PATH";
	//const char *env_p = getenv(name);
	
	while(1)
	{
		input = readline("Minishell>$ ");

		if (!input)
            break;
		if (*input)
			add_history(input);
		if (!strcmp(input, "exit"))
			return(free(input),0);
		else if (!ft_strncmp(input, "pwd", 3) && (input[3] == '\0' || input[3] == ' '))
		{
			cwd = getcwd(NULL, 0);
			if (cwd)
			{
				printf("%s\n", cwd);
				free(cwd);
			}
		}
		else if (ft_strncmp(input, "echo", 4) == 0 && (input[4] == ' ' || input[4] == '\0'))
			handle_echo(input);
		else
			printf("%s: command not found\n", input);

	//free(cwd);
	free(input);
	}
	return (0);
}
