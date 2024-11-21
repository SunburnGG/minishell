/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/27 09:08:22 by max               #+#    #+#             */
/*   Updated: 2024/11/19 17:57:40 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	recursive_handle_command_node(t_data *data, t_cmd *table)
{
	if (table == NULL)
		return (false);
	if (expand_has_syntax_errors(table, data) || table->syntaxe_error)
	{
		recursive_handle_command_node(data, table->next);
		return (false);
	}
	if (!node_tokenization(data, table))
		return (true);
	if (!redir_tokenization(&(table->token), table, data))
		return (true);
	if (redirection_syntax_errors(table->token))
		return (true);
	if (!create_redirection_lst(table->token, &(table->redir)))
		return (true);
	if (!recursive_handle_expand_token(table->token, data))
		return (true);
	table->args = create_args_array(table);
	if (!table->args)
		return (true);
	return (recursive_handle_command_node(data, table->next));
}

static int	only_quotes(char *line)
{
	int	i;

	i = 0;
	if (line[i] == '\'')
	{
		while (line[i] != '\0')
		{
			if (line[i] != '\'')
				return (1);
			++i;
		}
		return (0);
	}
	else if (line[i] == '"')
	{
		while (line[i] != '\0')
		{
			if (line[i] != '"')
				return (1);
			++i;
		}
		return (0);
	}
	return (1);
}

bool	parsing_management(t_data *data)
{
	if (*data->line == '\0')
		return (false);
	if (pipe_syntax_errors(data))
	{
		data->exit_status = 2;
		return (false);
	}
	if (quote_syntax_errors(data))
		return (false);
	if (only_quotes(data->line) == 0)
		return (false);
	if (!build_cmd_table(data))
		return (false);
	if (recursive_handle_command_node(data, data->cmd))
	{
		data->exit_status = 2;
		return (false);
	}
	return (true);
}
