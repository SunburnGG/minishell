/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/01 19:38:54 by max               #+#    #+#             */
/*   Updated: 2024/11/19 18:03:25 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	quotes_reset(t_data *data)
{
	data->simple_quote = false;
	data->double_quote = false;
}

static bool	check_close_quote(t_data *data)
{
	if (data->simple_quote || data->double_quote)
	{
		print_syntax_error(QUOTE);
		return (true);
	}
	return (false);
}

void	opening_and_closing_quotes(char c, t_data *data)
{
	if (c == '\'' && data->double_quote == false)
	{
		if (data->simple_quote == false)
			data->simple_quote = true;
		else
			data->simple_quote = false;
	}
	else if (c == '"' && data->simple_quote == false)
	{
		if (data->double_quote == false)
			data->double_quote = true;
		else
			data->double_quote = false;
	}
}

bool	quote_syntax_errors(t_data *data)
{
	int		i;
	char	*str;

	i = 0;
	str = data->line;
	quotes_reset(data);
	while (str[i] != '\0')
	{
		if (str[i] == '"' || str[i] == '\'')
			opening_and_closing_quotes(str[i], data);
		else if (str[i] == '|' && !data->double_quote
			&& !data->simple_quote && check_close_quote(data))
		{
			quotes_reset(data);
			return (true);
		}
		++i;
	}
	if (check_close_quote(data))
	{
		quotes_reset(data);
		return (true);
	}
	quotes_reset(data);
	return (false);
}
