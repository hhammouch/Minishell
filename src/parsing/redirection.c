/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hmtioui <hmtioui@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 11:04:17 by hhammouc          #+#    #+#             */
/*   Updated: 2025/08/23 10:55:27 by hmtioui          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_cmd	*command_init(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	cmd->heredoc = NULL;
	cmd->infile = NULL;
	cmd->outfile = NULL;
	cmd->next = NULL;
	cmd->cmd_path = NULL;
	cmd->pid = -1;
	cmd->pipe = 0;
	cmd->append = 0;
	return (cmd);
}

void	redirection_update(char ***list, t_token *current)
{
	int		i;
	char	**new_list;

	if (!*list)
	{
		*list = ft_calloc(2, sizeof(char *));
		if (!*list)
			return ;
		(*list)[0] = ft_strdup(current->next->value);
		return ;
	}
	i = 0;
	while ((*list)[i])
		i++;
	new_list = ft_calloc(i + 2, sizeof(char *));
	if (!new_list)
		return ;
	i = -1;
	while ((*list)[++i])
		new_list[i] = (*list)[i];
	new_list[i] = ft_strdup(current->next->value);
	new_list[i + 1] = NULL;
	free(*list);
	*list = new_list;
}

static void	redirection_process(t_cmd *cmd, t_token *current)
{
	if (current->next)
	{
		if (current->type == TOKEN_REDIR_IN)
		{
			if (current->next)
			{
				free(cmd->infile);
				cmd->infile = ft_strdup(current->next->value);
			}
		}
		else if (current->type == TOKEN_REDIR_OUT
			|| current->type == TOKEN_REDIR_APPEND)
		{
			redirection_update(&cmd->outfile, current);
			if (current->type == TOKEN_REDIR_APPEND)
				cmd->append = 1;
			if (current->type == TOKEN_REDIR_OUT)
				cmd->append = 0;
		}
		else if (current->type == TOKEN_HEREDOC)
			redirection_update(&cmd->heredoc, current);
	}
}

static t_cmd	*pip_handele(t_cmd *cmd, t_cmd **cmds)
{
	t_cmd	*command;

	cmd->pipe = 1;
	cmd_push_back(cmds, cmd);
	command = command_init();
	if (!command)
		return (NULL);
	return (command);
}

void	token_parse(t_token *tokens, t_cmd **cmds)
{
	t_token	*token;
	t_cmd	*cmd;

	cmd = command_init();
	token = tokens;
	if (!cmd)
		return ;
	while (token)
	{
		if (token->type == TOKEN_WORD)
			cmd->args = ft_lockstr(cmd->args, token->value);
		else if (token->type == TOKEN_PIPE)
			cmd = pip_handele(cmd, cmds);
		else
		{
			redirection_process(cmd, token);
			if (token->next)
				token = token->next;
			else
				break ;
		}
		token = token->next;
	}
	cmd_push_back(cmds, cmd);
}
