/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 16:50:28 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/24 12:46:38 by hhammouc         ###   ########.fr       */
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
	*cmds = parce(input, env); //pars
	if (!cmds)
	{
		free_command_list(cmds);
		free(input);
		free_2d_array(envi);
		return ;
	}
	cur = *cmds;
	execut(cmds, env, envi, &fd);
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
	signals_setup();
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
