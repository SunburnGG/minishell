/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_list.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/13 00:52:48 by max               #+#    #+#             */
/*   Updated: 2024/11/19 22:52:28 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_redir	*new_redirection_node(char *content, t_rtype type)
{
	t_redir	*node;

	if (content == NULL)
		return (NULL);
	node = malloc(sizeof(t_redir));
	if (node == NULL)
	{
		free(content);
		return (NULL);
	}
	node->content = content;
	node->type = type;
	node->next = NULL;
	return (node);
}

t_redir	*redirection_node_add_back(t_redir *lst, t_redir *new)
{
	t_redir	*tmp;

	if (new == NULL)
		return (NULL);
	if (!lst)
	{
		lst = new;
		return (lst);
	}
	tmp = lst;
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = new;
	return (lst);
}

bool	create_redirection_lst(t_tokens *lst, t_redir **redir_list)
{
	t_tokens (*current) = lst;
	t_redir (*save_lst) = NULL;
	while (current)
	{
		if (is_redirection_token(current->word))
		{
			*redir_list = create_redirection_node(current, *redir_list);
			current = current->next->next;
		}
		else
		{
			current->not_redir = true;
			current = current->next;
			continue ;
		}
		if (!*redir_list)
		{
			clean_redirection_lst(save_lst);
			return (false);
		}
		save_lst = *redir_list;
	}
	return (true);
}
