/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_args.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/16 11:13:37 by max               #+#    #+#             */
/*   Updated: 2024/11/19 17:38:07 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	calculate_cmd_and_args(t_tokens *token)
{
	t_tokens	*current;
	int			nbr;

	nbr = 0;
	current = token;
	while (current)
	{
		if (current->not_redir)
			nbr++;
		current = current->next;
	}
	return (nbr);
}

static char	**fill_array(char **args, t_tokens *token)
{
	int			i;
	t_tokens	*current;

	i = 0;
	current = token;
	while (current)
	{
		if (current->not_redir == true)
		{
			args[i] = ft_strdup(current->word);
			if (!args[i])
			{
				clean_args(args);
				return (NULL);
			}
			i++;
		}
		current = current->next;
	}
	return (args);
}

char	**create_args_array(t_cmd *table)
{
	char	**args;
	int		number_of_args;

	number_of_args = calculate_cmd_and_args(table->token);
	args = ft_calloc((size_t)(number_of_args + 1), sizeof(char *));
	if (!args)
		return (NULL);
	args = fill_array(args, table->token);
	if (!args)
		return (NULL);
	return (args);
}
