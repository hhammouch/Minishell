/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execut_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 13:04:30 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/22 13:24:37 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	stdin_dup(t_fd *fd, int newfd)
{
	if (newfd < 0)
		return (1);
	if (dup2(newfd, STDERR_FILENO) == -1)
	{
		perror("minishell: dup2");
		fds_close(fd);
		return (1);
	}
	return (0);
}

int	stdout_dup(t_fd *fd, int newfd)
{
	if (newfd < 0)
		return (1);
	if (dup2(newfd, STDERR_FILENO) == -1)
	{
		perror("minishell: dup2");
		fds_close(fd);
		return (1);
	}
	return (0);
}
