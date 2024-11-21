/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_cmd_table.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/26 19:07:48 by max               #+#    #+#             */
/*   Updated: 2024/11/19 17:07:58 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	initialize_node(t_cmd *node, void *content)
{
	node->syntaxe_error = false;
	node->message_error = NULL;
	node->simple_cmd = content;
	node->args = NULL;
	node->token = NULL;
	node->redir = NULL;
	node->next = NULL;
}

bool	cmd_table_node_add_back(t_cmd **lst, t_cmd *new)
{
	t_cmd	*tmp;

	if (new == NULL)
		return (false);
	if (!*lst)
	{
		*lst = new;
		return (true);
	}
	tmp = *lst;
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = new;
	return (true);
}

t_cmd	*new_cmd_table_node(void *content)
{
	t_cmd	*node;

	node = malloc(sizeof(t_cmd));
	if (node == NULL)
	{
		if (content)
			free(content);
		return (NULL);
	}
	initialize_node(node, content);
	return (node);
}

bool	build_cmd_table(t_data *data)
{
	int		i;
	char	*line_start;

	i = 0;
	line_start = data->line;
	while (data->line[i] != '\0')
	{
		opening_and_closing_quotes(data->line[i], data);
		if ((data->line[i] == '|'
				&& !data->double_quote
				&& !data->simple_quote)
			|| data->line[i + 1] == '\0')
		{
			line_start = ft_strdup_simple_cmd(line_start, data);
			if (line_start == NULL
				|| !cmd_table_node_add_back(&(data->cmd),
					new_cmd_table_node(line_start)))
			{
				return (false);
			}
			line_start = &data->line[i + 1];
		}
		i++;
	}
	return (true);
}
