/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   linked_list.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/14 09:42:47 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/11 12:08:17 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	cmd_push_back(t_cmd **head, t_cmd *node)
{
	t_cmd	**last;

	last = head;
	if (!node || !head)
		return ;
	while (*last)
		last = &(*last)->next;
	*last = node;
}

t_token	*add_node(char *value, t_tk_type type)
{
	t_token	*node;

	node = malloc(sizeof(t_token));
	if (!node)
		return (NULL);
	node->value = value;
	node->next = NULL;
	node->prev = NULL;
	node->type = type;
	return (node);
}

void	push_back(char *value, t_token **head, t_tk_type type)
{
	t_token	*tmp;
	t_token	*new;

	if (!value)
		return ;
	new = add_node(value, type);
	if (!new || !head)
		return ;
	if (*head == NULL)
		*head = new;
	else
	{
		tmp = *head;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
		new->prev = tmp;
	}
}
