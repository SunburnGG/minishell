/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 22:48:34 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 22:48:48 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*rm_doll(char *str, int i)
{
	while (str[i])
	{
		str[i] = '\0';
		i++;
	}
	return (str);
}

char	*remove_dollars_before_quote(char *str, t_data *data)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (str[i])
	{
		opening_and_closing_quotes(str[i], data);
		if ((!strncmp(&str[i], "$\"", 2)
				|| !strncmp(&str[i], "$'", 2))
			&& !data->simple_quote && !data->double_quote)
		{
			i++;
		}
		else if (!strncmp(&str[i], "$", 1)
			&& ft_isdigit(str[i + 1]) && !data->simple_quote)
		{
			i += 2;
		}
		else
			str[j++] = str[i++];
	}
	return (rm_doll(str, j));
}
