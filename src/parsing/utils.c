/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 18:38:42 by mmauchre          #+#    #+#             */
/*   Updated: 2024/11/19 18:30:23 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	increment(int *i, int *expanded_len)
{
	(*i)++;
	(*expanded_len)++;
}

char	*skype_space_ptr(char *str)
{
	while ((*str == 9 || *str == 32) && *str)
		str++;
	return (str);
}

void	skype_space(char *str, int *i)
{
	while (is_space(*str) && *str)
	{
		(*i)++;
		str++;
	}
}

void	free_old_node(t_tokens *node)
{
	free(node->word);
	node->word = NULL;
	free(node);
}

bool	have_redirections(char *str, t_data *data)
{
	int	i;

	i = 0;
	while (str[i])
	{
		opening_and_closing_quotes(str[i], data);
		if ((str[i] == '<' || str[i] == '>')
			&& !data->double_quote
			&& !data->simple_quote)
		{
			return (true);
		}
		i++;
	}
	quotes_reset(data);
	return (false);
}
