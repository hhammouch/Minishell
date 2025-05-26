/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 09:55:14 by hhammouc          #+#    #+#             */
/*   Updated: 2025/05/26 10:27:33 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"


int cd_handel(char **input)
{
	char	*target_dir;
	char	*cdw;
	char 	*tmp;

	target_dir = NULL;
	if (!input[1])
	{
		target_dir = getenv("HOME");
		if (!target_dir)
		{
			perror("getenv");
			return (1);
		}
		if (chdir(target_dir) != 0)
			perror("cd failed");
	}
	else if (input[1][0] == '/')
	{
		if (chdir(input[1]) != 0)
			perror("cd failed");
	}
	else
	{
		cdw = getcwd(NULL, 0);
		if (!cdw)
		{
			perror("getcwd");
				return (1);
		}
		tmp = ft_strjoin(cdw, "/");
		target_dir = ft_strjoin(tmp, input[1]);
		free(cdw);
		free(tmp);
		if (chdir(target_dir) != 0)
			perror("cd failed");
		if (input && input[0][0] != '/')
			free(target_dir);
	}
		return 0;
}