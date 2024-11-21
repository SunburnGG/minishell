/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/26 12:33:20 by max               #+#    #+#             */
/*   Updated: 2024/11/21 03:16:11 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	clean_variable_lst(t_data *data)
{
	t_variable	*current;
	t_variable	*next;

	if (data == NULL || data->variable == NULL)
		return ;
	current = data->variable;
	while (current != NULL)
	{
		next = current->next;
		free(current);
		current = next;
	}
	data->variable = NULL;
}

void	clean_all(t_data *data)
{
	if (data->line != NULL)
	{
		free(data->line);
		data->line = NULL;
	}
	if (data->variable)
		clean_variable_lst(data);
	if (data->cmd)
		clean_cmd_table(data);
}

void	clean_cmd_table(t_data *data)
{
	t_cmd	*current_cmd;
	t_cmd	*next_cmd;

	current_cmd = data->cmd;
	while (current_cmd != NULL)
	{
		next_cmd = current_cmd->next;
		if (current_cmd->token)
			clean_token_lst(&current_cmd->token);
		if (current_cmd->redir)
			clean_redirection_lst(current_cmd->redir);
		if (current_cmd->simple_cmd)
			free(current_cmd->simple_cmd);
		if (current_cmd->message_error)
			free(current_cmd->message_error);
		if (current_cmd->args)
			clean_args(current_cmd->args);
		free(current_cmd);
		current_cmd = next_cmd;
	}
	data->cmd = NULL;
}

void	clean_token_lst(t_tokens **lst)
{
	t_tokens	*next_lst;

	if (*lst == NULL)
		return ;
	while (*lst != NULL)
	{
		next_lst = (*lst)->next;
		if ((*lst)->word)
		{
			free((*lst)->word);
			(*lst)->word = NULL;
		}
		free(*lst);
		*lst = next_lst;
	}
}

void	clean_redirection_lst(t_redir *lst)
{
	t_redir	*next_lst;

	if (lst == NULL)
		return ;
	while (lst != NULL)
	{
		next_lst = lst->next;
		if (lst->content)
			free(lst->content);
		free(lst);
		lst = next_lst;
	}
}
