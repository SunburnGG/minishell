/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections_tokenization.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/11 22:47:09 by max               #+#    #+#             */
/*   Updated: 2024/11/19 21:54:24 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_tokens	*create_redirection_token(t_tokens *lst, char *str, int *i)
{
	if (!ft_strncmp(str, "<<", 2))
	{
		if (!token_node_add_back(&lst, new_token_node(heredoc_token())))
			return (NULL);
		(*i)++;
	}
	else if (!ft_strncmp(str, ">>", 2))
	{
		if (!token_node_add_back(&lst, new_token_node(append_redirect_token())))
			return (NULL);
		(*i)++;
	}
	else if (!ft_strncmp(str, "<", 1))
	{
		if (!token_node_add_back(&lst, new_token_node(input_redirect_token())))
			return (NULL);
	}
	else if (!ft_strncmp(str, ">", 1))
	{
		if (!token_node_add_back(&lst, new_token_node(output_redirect_token())))
			return (NULL);
	}
	return (lst);
}

t_tokens	*create_redirection_token_content(t_tokens *lst, char *str, int *i)
{
	if (!token_node_add_back(&lst,
			new_token_node(redirection_token_content(str))))
	{
		return (NULL);
	}
	(*i) += ft_strlen_redir_token_content(str) - 1;
	return (lst);
}

static t_tokens	*split_token(char *str)
{
	int			i;
	t_tokens	*lst;
	t_tokens	*save_lst;

	i = 0;
	lst = NULL;
	save_lst = NULL;
	while (str[i])
	{
		if (is_redirection_token(&str[i]))
			lst = create_redirection_token(lst, &str[i], &i);
		else
			lst = create_redirection_token_content(lst, &str[i], &i);
		if (!lst)
		{
			clean_token_lst(&save_lst);
			return (NULL);
		}
		save_lst = lst;
		if (str[i])
			i++;
	}
	return (lst);
}

bool	redir_tokenize(t_tokens **new_lst, t_tokens **current, t_data *data)
{
	if (have_redirections((*current)->word, data)
		&& ft_strlen((*current)->word) > 2)
	{
		if (!token_lst_add_back(new_lst, split_token((*current)->word)))
		{
			clean_new_and_old_token_lst(new_lst, current);
			return (false);
		}
		free((*current)->word);
	}
	else
	{
		if (!token_node_add_back(new_lst, new_token_node((*current)->word)))
		{
			clean_new_and_old_token_lst(new_lst, current);
			return (false);
		}
	}
	return (true);
}

bool	redir_tokenization(t_tokens **lst, t_cmd *table, t_data *data)
{
	t_tokens	*current;
	t_tokens	*new_lst;
	t_tokens	*next_node;

	current = *lst;
	new_lst = NULL;
	while (current != NULL)
	{
		next_node = current->next;
		if (!redir_tokenize(&new_lst, &current, data))
		{
			table->token = NULL;
			return (false);
		}
		free(current);
		current = next_node;
	}
	*lst = new_lst;
	return (true);
}
