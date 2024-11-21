/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_pipe_and_quote.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/03 22:55:48 by max               #+#    #+#             */
/*   Updated: 2024/11/19 22:41:08 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	update_cmd_table(t_cmd *table, t_data *data)
{
	table->syntaxe_error = true;
	table->message_error = ft_strdup("minishell: error: Bad substitution\n");
	if (table->message_error == NULL)
		clean_all(data);
}

static bool	brace_not_closed_or_bad_syntax(char *str)
{
	while (*str)
	{
		if (!is_alnum_(*str) && *str != CLOSING_BRACE)
			return (true);
		if (*str == CLOSING_BRACE)
			return (false);
		str++;
	}
	return (true);
}

static bool	next_node_is_empty(char *str)
{
	while (*str && *str != '|')
	{
		if (!(*str == 32 || *str == 9))
			return (false);
		str++;
	}
	return (true);
}

bool	expand_has_syntax_errors(t_cmd *table, t_data *data)
{
	char	*str;

	str = table->simple_cmd;
	while (*str)
	{
		opening_and_closing_quotes(*str, data);
		if (!data->simple_quote
			&& (!ft_strncmp(str, "${", 2))
			&& (!is_alpha(str[2])
				|| brace_not_closed_or_bad_syntax(str + 2)))
		{
			update_cmd_table(table, data);
			quotes_reset(data);
			return (true);
		}
		str++;
	}
	quotes_reset(data);
	return (false);
}

bool	pipe_syntax_errors(t_data *data)
{
	char	*str;

	str = skype_space_ptr(data->line);
	if (*str == '|')
	{
		print_syntax_error(PIPE);
		return (true);
	}
	while (*str)
	{
		opening_and_closing_quotes(*str, data);
		if (*str == '|'
			&& !data->double_quote
			&& !data->simple_quote
			&& (next_node_is_empty(&str[1])))
		{
			print_syntax_error(PIPE);
			return (true);
		}
		str++;
	}
	return (false);
}
