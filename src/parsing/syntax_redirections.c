/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_redirections.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/12 19:11:03 by max               #+#    #+#             */
/*   Updated: 2024/11/19 21:50:43 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_redirection_token(char *word)
{
	return (!ft_strncmp(word, "<<", 2)
		|| !ft_strncmp(word, ">>", 2)
		|| !ft_strncmp(word, "<", 1)
		|| !ft_strncmp(word, ">", 1));
}

int	redirection_type(char *word)
{
	if (!ft_strncmp(word, "<<", 2))
		return (HEREDOC);
	else if (!ft_strncmp(word, ">>", 2))
		return (APPEND);
	else if (!ft_strncmp(word, "<", 2))
		return (INFILE);
	else if (!ft_strncmp(word, ">", 2))
		return (OUTFILE);
	return (false);
}

int	redirection_syntax_errors(t_tokens *token)
{
	t_tokens	*current;

	current = token;
	while (current)
	{
		if (current->next == NULL && is_redirection_token(current->word))
		{
			ft_putstr_fd("minishell: syntax error ", 2);
			ft_putstr_fd("near unexpected token `newline'\n", 2);
			return (true);
		}
		if (current->next != NULL)
		{
			if (is_redirection_token(current->word)
				&& is_redirection_token(current->next->word))
			{
				print_syntax_error(redirection_type(current->word));
				return (true);
			}
		}
		current = current->next;
	}
	return (false);
}
