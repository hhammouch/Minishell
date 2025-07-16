/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:37:15 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/14 12:42:55 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	exec(t_cmd **cmds, t_env **env, char **envi, t_fd *fd)
{
	t_cmd	*current;
	int		pip;

	current = *cmds;
	pip = 0;
	while (current)
	{
		if (current->args && is_builtin(current->args[0]) && !current->pipe)
		
		current = current->next;
	}
}