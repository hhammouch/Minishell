/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 13:50:28 by hhammouc          #+#    #+#             */
/*   Updated: 2025/06/24 08:59:00 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	push_env(t_env **head, char *value)
{
	t_env	*node;
	t_env	*tmp;

	if (!head || !value)
		return ;
	node = malloc(sizeof(t_env));
	if (!node)
		return ;
	node->value = ft_strdup(value);
	if (!node->value)
	{
		free(node);
		return ;
	}
	node->next = NULL;
	if (!*head)
		*head = node;
	else
	{
		tmp = *head;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = node;
	}
}

int	ft_envinit(t_env **env, char **envi)
{
	int	i;

	i = 0;
	if (!env || !envi)
		return (0);
	*env = NULL;
	while (envi[i])
		push_env(env, envi[i++]);
	return (1);
}
