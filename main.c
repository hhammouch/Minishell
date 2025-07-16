/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:50:28 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/16 11:12:56 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int		g_exit;

void	process_input(char *input, t_cmd **cmds, t_env **env)
{
	char	**envi;
	t_fd	fd;
	t_cmd	*cur;
	//int		pip;

	fds_init(&fd);
	envi = env_to_str(*env);
	if (*input)
		add_history(input);
	printf("\n🚀 Processing input: '%s'\n", input); //remove
	*cmds = parce(input, env); //pars
	if (!cmds)
	{
		free_command_list(cmds);
		free(input);
		free_2d_array(envi);
		return ;
	}
	
	cur = *cmds;
	print_parsed_commands(*cmds); //remove
	//exec
	//free
}

int main(int argc, char **argv, char **envi)
{
	char	*input;
	t_env	*env;
	t_cmd	*cmds;

	(void)argv;
	(void)argc;
	cmds = NULL;
	//setup signals
	ft_envinit(&env, envi);
	ft_shell_lvl(&env);

	while (1)
	{
		input = readline("minishell>$ ");
		if (!input)
		{
			printf("exit\n");
			break;
		}
		process_input(input, &cmds, &env);
		free(input);
		//printf("=======> %s\n", get_env_value(env, "HOME"));
	}
	return (g_exit);
}



// int main(int argc, char **argv, char **env)
// {
// 	(void)argv;
// 	(void)argc;
// 	char *input;
// 	char *cwd;
// 	char **arr;
// 	//const char *name = "PATH";
// 	//const char *env_p = getenv(name);

// 	int i = 0;
	
// 	while(1)
// 	{
// 		signal_handle();
// 		input = readline("Minishell>$ ");
// 		if (!input)
// 			break;
// 		if (*input)
// 			add_history(input);
		
// 		arr = ft_split(input, ' ');

// 		if (!arr || !arr[0])
// 		{
// 			free(input);
// 			if (arr)
// 				free(arr);
// 			continue;
//         }
// 		if (!strcmp(arr[0], "exit"))
// 			exit_handler(arr);
// 		else if (!ft_strncmp(arr[0], "env", 3) && (arr[0][3] == '\0' || arr[0][3] == ' '))
// 		{
// 			while(env[i])
// 				printf("%s\n",env[i++]);
// 		}
// 		else if (!ft_strncmp(arr[0], "cd", 2) && (arr[0][2] == '\0' || arr[0][2] == ' '))
// 			cd_handel(arr);
// 		else if (!ft_strncmp(arr[0], "pwd", 3) && (arr[0][3] == '\0' || arr[0][3] == ' '))
// 		{
// 			cwd = getcwd(NULL, 0);
// 			if (cwd)
// 			{
// 				printf("%s\n", cwd);
// 				free(cwd);
// 			}
// 		}
// 		else if (ft_strncmp(input, "echo", 4) == 0 && (input[4] == ' ' || input[4] == '\0'))
// 			handle_echo(input);
// 		else
// 			execute_command(arr);

// 	//free(cwd);
// 	free(input);
// 	}
// 	return (0);
// }

