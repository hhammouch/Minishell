/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/24 12:57:55 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/24 16:16:33 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static char	*get_cmd_path(char **paths, char *cmd)
{
	int		i;
	char	*full_path;
	char	*temp;

	i = 0;
	if (!paths || !cmd || !*cmd)
		return (NULL);
	while (paths[i])
	{
		temp = ft_strjoin(paths[i], "/");
		if (!temp)
			return (NULL);
		full_path = ft_strjoin(temp, cmd);
		free(temp);
		if (!full_path)
			return (NULL);
		if (access(full_path, X_OK) == 0)
			return (full_path);
		free(full_path);
		i++;
	}
	return (NULL);
}

static char	**get_paths(char **envi)
{
	int		i;
	char	**paths;

	i = 0;
	if (!envi)
		return (NULL);
	while (envi[i])
	{
		if (ft_strncmp(envi[i], "PATH=", 5) == 0)
		{
			paths = ft_split(envi[i] + 5, ':');
			if (!paths)
				return (NULL);
			return (paths);
		}
		i++;
	}
	return (NULL);
}

int	set_executable_paths(char **envi, t_cmd *cmds)
{
	char	**paths;

	if (!envi || !cmds)
		return (0);
	paths = get_paths(envi);
	while (cmds)
	{
		if (cmds->args && cmds->args[0])
		{
			if (ft_strchr(cmds->args[0], '/') || !ft_strncmp(cmds->args[0],
					"./", 2))
				cmds->cmd_path = ft_strdup(cmds->args[0]);
			else if (paths)
				cmds->cmd_path = get_cmd_path(paths, cmds->args[0]);
		}
		cmds = cmds->next;
	}
	free_2d_array(paths);
	return (1);
}
