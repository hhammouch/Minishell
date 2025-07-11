/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hhammouc <hhammouc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 17:12:14 by hhammouc          #+#    #+#             */
/*   Updated: 2025/07/11 18:28:54 by hhammouc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

t_tk_type	get_token_type(char *line, int *i)
{
	if (line[*i] == '&' && line[*i + 1] == '&')
		return ((*i) += 2, TOKEN_AND);
	else if (line[*i] == '|' && line[*i + 1] == '|')
		return ((*i) += 2, TOKEN_OR);
	else if (line[*i] == '<' && line[*i + 1] == '<')
		return ((*i) += 2, TOKEN_HEREDOC);
	else if (line[*i] == '>' && line[*i + 1] == '>')
		return ((*i) += 2, TOKEN_REDIR_APPEND);
	else if (line[*i] == '>')
		return ((*i)++, TOKEN_REDIR_OUT);
	else if (line[*i] == '<')
		return ((*i)++, TOKEN_REDIR_IN);
	else if (line[*i] == '|')
		return ((*i)++, TOKEN_PIPE);
	else
		return (TOKEN_WORD);
}

char	*alloc_result(char *result, char *tmp)
{
	char	*new_result;

	if (!tmp)
		tmp = ft_strdup("");
	if (!result)
		return (tmp);
	new_result = ft_strjoin(result, tmp);
	free(result);
	free(tmp);
	return (new_result);
}

char	**ft_lockstr(char **arr, char *new_str)
{
	int		i;
	char	**new_arr;

	i = 0;
	if (!arr)
	{
		new_arr = malloc(2 * sizeof(char *));
		if (!new_arr)
			return (NULL);
		new_arr[0] = ft_strdup(new_str);
		new_arr[1] = NULL;
		return (new_arr);
	}
	while (arr[i])
		i++;
	new_arr = malloc((i + 2) * sizeof(char *));
	if (!new_arr)
		return (NULL);
	ft_memcpy(new_arr, arr, i * sizeof(char *));
	new_arr[i] = ft_strdup(new_str);
	new_arr[i + 1] = NULL;
	free(arr);
	return (new_arr);
}

int	is_special_char(char *line, int i)
{
	return ((line[i] == '&' && line[i + 1] == '&')
		|| (line[i] == '|' && line[i + 1] == '|')
		|| (line[i] == '>' && line[i + 1] == '>')
		|| (line[i] == '<' && line[i + 1] == '<')
		|| line[i] == '>' || line[i] == '|' || line[i] == '<');
}

t_cmd	*input_tokenizer(char *input, t_env **env)
{
	t_token	*tk_list;
	t_cmd	*cmds;
	int		i;

	printf("🔍 Tokenizing input: '%s'\n", input); //remove
	tk_list = NULL;
	cmds = NULL;
	i = 0;
	while (input[i])
	{
		if (input[i] == ' ' || input[i] == '\t' || input[i] == '\r')
			i++;
		else
			token_process(&tk_list, input, &i, env);
	}
	print_tokens_debug(tk_list); //remove
    
    printf("🔧 Parsing tokens into commands...\n"); //remove
	token_parse(tk_list, &cmds);
	free_token_list(&tk_list);
	return (cmds);
}
