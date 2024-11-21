/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection_node.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/14 10:13:32 by max               #+#    #+#             */
/*   Updated: 2024/11/19 22:50:25 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_redir	*heredoc_node(t_tokens *token, t_redir *lst)
{
	char	*content;

	content = ft_strdup(token->next->word);
	if (!content)
		return (NULL);
	lst = redirection_node_add_back(lst,
			new_redirection_node(content, HEREDOC));
	if (!lst)
		return (NULL);
	return (lst);
}

static t_redir	*append_node(t_tokens *token, t_redir *lst)
{
	char	*content;

	content = ft_strdup(token->next->word);
	if (!content)
		return (NULL);
	lst = redirection_node_add_back(lst,
			new_redirection_node(content, APPEND));
	if (!lst)
		return (NULL);
	return (lst);
}

static t_redir	*outfile_node(t_tokens *token, t_redir *lst)
{
	char	*content;

	content = ft_strdup(token->next->word);
	if (!content)
		return (NULL);
	lst = redirection_node_add_back(lst,
			new_redirection_node(content, OUTFILE));
	if (!lst)
		return (NULL);
	return (lst);
}

static t_redir	*infile_node(t_tokens *token, t_redir *lst)
{
	char	*content;

	content = ft_strdup(token->next->word);
	if (!content)
		return (NULL);
	lst = redirection_node_add_back(lst, new_redirection_node(content, INFILE));
	if (!lst)
		return (NULL);
	return (lst);
}

t_redir	*create_redirection_node(t_tokens *token, t_redir *lst)
{
	if (!ft_strncmp(token->word, "<<", 2))
		lst = heredoc_node(token, lst);
	else if (!ft_strncmp(token->word, ">>", 2))
		lst = append_node(token, lst);
	else if (!ft_strncmp(token->word, "<", 1))
		lst = infile_node(token, lst);
	else if (!ft_strncmp(token->word, ">", 1))
		lst = outfile_node(token, lst);
	if (!lst)
		return (NULL);
	return (lst);
}
