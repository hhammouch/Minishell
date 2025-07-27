/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/24 09:34:42 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/27 11:29:32 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static void	set_quote_status(int *open, int *i, int nb)
{
	(*i)++;
	*open = nb;
}

int	has_unclosed_quotes(char *input)
{
	int	i;
	int	open;

	i = 0;
	open = 0;
	while (input[i])
	{
		if (i > 0 && input[i - 1] == '\\')
			i++;
		else if (open == 0 && input[i] == '\"')
			set_quote_status(&open, &i, 1);
		else if (open == 0 && input[i] == '\'')
			set_quote_status(&open, &i, 2);
		else if ((open == 1 && input[i] == '\"')
			|| (open == 2 && input[i] == '\''))
			set_quote_status(&open, &i, 0);
		else
			i++;
	}
	return (open);
}

static int	check_pipe_errors(char *input)
{
	int	i;

	i = 0;
	while (input[i] == ' ' || input[i] == '\t' || input[i] == '\r')
		i++;
	if (input[i] == '|')
		return (g_exit = 2,
			ft_putendl_fd("syntax error near unexpected token ", 2), 1);
	while (input[i])
	{
		if (input[i] == '|' && input[i + 1] != '|')
		{
			i++;
			while (input[i] == ' ' || input[i] == '\t' || input[i] == '\r')
				i++;
			if (input[i] == '|')
				return (g_exit = 258,
					ft_putendl_fd("syntax error near unexpected token ", 2), 1);
			if (input[i] == '\0')
				return (g_exit = 258,
					ft_putendl_fd("syntax error near unexpected token ", 2), 1);
		}
		i++;
	}
	return (0);
}

t_cmd	*parce(char *input, t_env **env)
{
	t_cmd	*cmds;

	(void)env;
	cmds = NULL;
	if (!input || !*input)
		return (NULL);
	if (has_unclosed_quotes(input))
		return (g_exit = 2,
			ft_putendl_fd("syntax error near unexpected", 2), NULL);
	if (ambiguous_redirection(input, *env))
		return (g_exit = 1, ft_putendl_fd("ambiguous redirect", 2), NULL);
	if (redirect_errors(input))
		return (NULL);
	if (check_pipe_errors(input))
		return (NULL);
	cmds = input_tokenizer(input, env);
	return (cmds);
}

void	env_expand(char *input, int *i, t_env **env, char **result)
{
	(*i)++;
	if (input[*i] == '?')
	{
		(*i)++;
		*result = alloc_result(*result, ft_itoa(g_exit));
		if (input[*i] && input[*i + 1] == '|')
			g_exit = 0;
		return ;
	}
	if (ft_isdigit(input[*i]))
	{
		(*i)++;
		return ;
	}
	if (ft_strncmp(input + *i, "UID", 3) == 0
		&& (!ft_isalnum(input[*i + 3]) && input[*i + 3] != '_'))
	{
		*i += 3;
		*result = alloc_result(*result, ft_itoa(getuid()));
		return ;
	}
	env_var_process(input, i, env, result);
}
