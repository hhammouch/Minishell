/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/22 13:10:39 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/22 13:15:34 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	fds_close(t_fd *fd)
{
	if (fd->infd >= 0)
	{
		close(fd->infd);
		fd->infd = -1;
	}
	if (fd->outfd >= 0)
	{
		close(fd->outfd);
		fd->outfd = -1;
	}
	if (fd->pipfd[0] >= 0)
	{
		close(fd->pipfd[0]);
		fd->pipfd[0] = -1;
	}
	if (fd->pipfd[1] >= 0)
	{
		close(fd->pipfd[1]);
		fd->pipfd[1] = -1;
	}
}