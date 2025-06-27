/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 09:34:42 by hhammouc          #+#    #+#             */
/*   Updated: 2025/06/25 10:03:16 by hhammouc         ###   ########.fr       */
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
		else if ((open == 1 && input[i] == '\"') ||
				(open == 2 && input[i] == '\''))
			set_quote_status(&open, &i, 0);
		else
			i++;
	}
	return (open);
}

t_cmd	*parce(char *input, t_env **env)
{
	t_cmd	*cmds;

	(void)env;
	cmds = NULL;
	if (!input || !*input)
		return (NULL);
	if (has_unclosed_quotes(input))
		return(g_exit = 2, ft_putendl_fd("syntax error near unexpected", 2), NULL);
	if (ambiguous_redirection(input, *env))
		return (g_exit = 2, ft_putendl_fd("ambiguous redirect", 2), NULL);
	if (redirect_errors(input, 0, NULL))
		return (NULL);
	return (cmds);
}