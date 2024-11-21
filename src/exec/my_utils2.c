/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   my_utils2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 17:04:53 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/21 02:52:13 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_builtin(t_cmd *cmd)
{
	if (!ft_strcmp(cmd->args[0], "cd")
		|| !ft_strcmp(cmd->args[0], "pwd")
		|| !ft_strcmp(cmd->args[0], "export")
		|| !ft_strcmp(cmd->args[0], "unset")
		|| !ft_strcmp(cmd->args[0], "env")
		|| !ft_strcmp(cmd->args[0], "exit")
		|| !ft_strcmp(cmd->args[0], "echo"))
	{
		return (1);
	}
	return (0);
}

t_cmd	*ft_lstnew(char **args)
{
	t_cmd	*node;

	node = malloc(sizeof (t_cmd));
	if (!node)
		return (NULL);
	node->args = args;
	node->redir = NULL;
	node->next = NULL;
	return (node);
}

void	ft_lstadd_back(t_cmd **lst, t_cmd *new)
{
	t_cmd	*temp;

	temp = *lst;
	if (!new)
		return ;
	if (!temp)
	{
		*lst = new;
		return ;
	}
	while (temp->next != NULL)
		temp = temp->next;
	temp->next = new;
}

void	ft_lstclear(t_cmd **lst)
{
	t_cmd	*current_node;
	t_cmd	*next_node;

	if (!lst)
		return ;
	current_node = *lst;
	while (current_node != NULL)
	{
		next_node = current_node->next;
		free(current_node);
		current_node = next_node;
	}
	*lst = NULL;
}
