/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/10 18:26:03 by max               #+#    #+#             */
/*   Updated: 2024/11/19 22:48:47 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_strncpy_expanded_word(char *variable_value, char *expanded_word)
{
	int	i;
	int	len;

	if (!variable_value)
		return ;
	i = 0;
	len = ft_strlen(variable_value);
	while (i < len)
	{
		expanded_word[i] = variable_value[i];
		i++;
	}
}

static char	*make_exp(char *word, char *expand, t_data *data)
{
	int (i) = 0;
	int (j) = 0;
	t_variable (*current) = data->variable;
	while (word[i])
	{
		opening_and_closing_quotes(word[i], data);
		if (!ft_strncmp(&word[i], "${", 2)
			&& isalpha_(word[i + 2]) && !data->simple_quote)
		{
			ft_strncpy_expanded_word(current->value, &expand[j]);
			i += skip_to_closing_brace(&word[i + 2]);
			j += ft_strlen(current->value);
			current = current->next;
		}
		else if (word[i] == '$' && isalpha_(word[i + 1]) && !data->simple_quote)
		{
			ft_strncpy_expanded_word(current->value, &expand[j]);
			i += skip_to_end_of_variable(&word[i + 1]);
			j += ft_strlen(current->value);
			current = current->next;
		}
		else
			expand[j++] = word[i++];
	}
	return (quotes_reset(data), expand);
}

char	*expand_management(char *word, t_data *data)
{
	int		expanded_word_len;
	char	*expanded_word;

	if (no_expand(word, data))
		return (word);
	expanded_word_len = calculate_expanded_len(word, data);
	if (data->error)
	{
		free(word);
		return (NULL);
	}
	expanded_word = malloc((expanded_word_len + 1) * sizeof(char));
	if (!expanded_word)
	{
		free(word);
		data->error = true;
		return (NULL);
	}
	expanded_word[expanded_word_len] = '\0';
	expanded_word = make_exp(word, expanded_word, data);
	if (word)
		free(word);
	return (expanded_word);
}

bool	recursive_handle_expand_token(t_tokens *token, t_data *data)
{
	if (token == NULL)
		return (true);
	token->word = expand_management(token->word, data);
	if (data->error)
	{
		data->error = false;
		return (false);
	}
	token->word = remove_unnecessary_quotes(token->word, data);
	if (data->variable)
		clean_variable_lst(data);
	return (recursive_handle_expand_token(token->next, data));
}
