/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_expand.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/10 11:48:10 by max               #+#    #+#             */
/*   Updated: 2024/11/19 22:58:19 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	no_expand(char *word, t_data *data)
{
	int	i;

	i = 0;
	while (word[i])
	{
		opening_and_closing_quotes(word[i], data);
		if (!ft_strncmp(&word[i], "${", 2)
			&& !data->simple_quote
			&& isalpha_(word[i + 2]))
		{
			quotes_reset(data);
			return (false);
		}
		else if (word[i] == '$'
			&& !data->simple_quote
			&& isalpha_(word[i + 1]))
		{
			quotes_reset(data);
			return (false);
		}
		i++;
	}
	quotes_reset(data);
	return (true);
}

int	make_var_value_lst_and_calculate_len(char *var_name, t_data *data)
{
	int	var_value_len;

	if (key_exists(data, var_name) == false)
	{
		variable_node_add_back(&(data->variable),
			new_variable_node("\a"));
		return (1);
	}
	var_value_len = ft_strlen(ft_getenv(data, var_name));
	if (!variable_node_add_back(&(data->variable),
			new_variable_node(ft_getenv(data, var_name))))
	{
		data->error = true;
		return (0);
	}
	return (var_value_len);
}

int	calc_var_val_brace_len(char *word, t_data *data)
{
	char	*variable_name;
	int		variable_len;
	int		variable_value_len;

	variable_len = ft_strlen_variable_name_with_brace(word);
	variable_name = malloc((variable_len + 1) * sizeof(char));
	if (variable_name == NULL)
	{
		data->error = true;
		return (0);
	}
	ft_strncpy_variable_name(variable_name, word, variable_len);
	variable_value_len = make_var_value_lst_and_calculate_len(variable_name,
			data);
	if (data->error)
	{
		free(variable_name);
		return (0);
	}
	free(variable_name);
	return (variable_value_len);
}

int	calc_var_val_nobrace_len(char *word, t_data *data)
{
	char	*variable_name;
	int		variable_len;
	int		variable_value_len;

	variable_len = ft_strlen_variable_name_without_brace(word);
	variable_name = malloc((variable_len + 1) * sizeof(char));
	if (variable_name == NULL)
	{
		data->error = true;
		return (0);
	}
	ft_strncpy_variable_name(variable_name, word, variable_len);
	variable_value_len = make_var_value_lst_and_calculate_len(variable_name,
			data);
	if (data->error)
	{
		free(variable_name);
		return (0);
	}
	free(variable_name);
	return (variable_value_len);
}

int	calculate_expanded_len(char *word, t_data *data)
{
	int (i) = 0;
	int (expanded_len) = 0;
	while (word[i])
	{
		opening_and_closing_quotes(word[i], data);
		if (!ft_strncmp(&word[i], "${", 2)
			&& isalpha_(word[i + 2]) && !data->simple_quote)
		{
			expanded_len += calc_var_val_brace_len(&word[i + 2], data);
			if (data->error)
				return (0);
			i += skip_to_closing_brace(&word[i + 2]);
		}
		else if (word[i] == '$' && isalpha_(word[i + 1]) && !data->simple_quote)
		{
			expanded_len += calc_var_val_nobrace_len(&word[i + 1], data);
			if (data->error)
				return (0);
			i += skip_to_end_of_variable(&word[i + 1]);
		}
		else
			increment(&i, &expanded_len);
	}
	return (quotes_reset(data), expanded_len);
}
