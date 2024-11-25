/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 15:41:07 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/25 13:57:25 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_key(char *arg)
{
	int		i;
	char	*key;

	i = 0;
	while (arg[i] != '=')
		++i;
	key = malloc(i + 1);
	if (!key)
		return (NULL);
	i = 0;
	while (arg[i] != '=')
	{
		key[i] = arg[i];
		++i;
	}
	key[i] = '\0';
	return (key);
}

static char	*get_value(char *arg)
{
	int		i;
	int		j;
	char	*value;

	i = 0;
	j = 0;
	while (arg[i] != '=')
		++i;
	value = malloc(ft_strlen(arg) + i);
	if (!value)
		return (NULL);
	++i;
	while (arg[i] != '\0')
	{
		value[j] = arg[i];
		++i;
		++j;
	}
	value[j] = '\0';
	return (value);
}

void	exp_chvalue(t_data *data, char *arg, int has_value)
{
	t_env	*env;
	char	*key;
	char	*value;

	if (has_value == 0)
		return ;
	env = data->env;
	key = get_key(arg);
	value = get_value(arg);
	while (env != NULL)
	{
		if (ft_strcmp(key, env->key) == 0)
		{
			free(env->value);
			env->value = ft_strdup(value);
			free(key);
			free(value);
			return ;
		}
		env = env->next;
	}
	return ;
}

bool	key_exists(t_data *data, char *arg)
{
	t_env	*env;
	char	*key;
	char	**split;

	env = data->env;
	while (env != NULL)
	{
		split = ft_split(arg, '=');
		key = split[0];
		if (ft_strcmp(key, env->key) == 0)
		{
			free_split(split);
			return (true);
		}
		free_split(split);
		env = env->next;
	}
	return (false);
}
