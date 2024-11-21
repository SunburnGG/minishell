/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/04 22:42:12 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 13:18:19 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int		uns_syntax(char *arg);
static void		del_env(t_data *data, char *name);
static t_env	*find_del(t_data **data, char *name);
static t_env	*find_prev(t_data **data, char *name);

int	ft_unset(t_data *data)
{
	t_cmd	*cmd;

	cmd = data->cmd;
	if (cmd->args[1] == NULL)
	{
		return (0);
	}
	if (uns_syntax(cmd->args[1]) != 0)
	{
		ft_putstr_fd("minishell: unset: ", 2);
		ft_putstr_fd(cmd->args[1], 2);
		ft_putstr_fd(": not a valid identifier\n", 2);
		return (1);
	}
	del_env(data, cmd->args[1]);
	return (0);
}

static int	uns_syntax(char *arg)
{
	int	i;

	if (is_digit(arg[0]))
		return (1);
	i = 0;
	while (arg[i])
	{
		if (is_alpha(arg[i]) == 0
			&& is_digit(arg[i]) == 0
			&& arg[i] != '_')
		{
			return (1);
		}
		++i;
	}
	return (0);
}

static void	del_env(t_data *data, char *name)
{
	t_env	*del;
	t_env	*prev;

	del = find_del(&data, name);
	if (del == NULL)
		return ;
	prev = find_prev(&data, name);
	if (prev == NULL)
		data->env = del->next;
	else
		prev->next = del->next;
	free(del->key);
	free(del->value);
	free(del);
}

static t_env	*find_del(t_data **data, char *name)
{
	t_env	*env;

	env = (*data)->env;
	while (env != NULL)
	{
		if (ft_strcmp(env->key, name) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}

static t_env	*find_prev(t_data **data, char *name)
{
	t_env	*env;
	t_env	*prev;

	env = (*data)->env;
	if (ft_strcmp(env->key, name) == 0)
		return (NULL);
	prev = env;
	env = env->next;
	while (env != NULL)
	{
		if (ft_strcmp(env->key, name) == 0)
			return (prev);
		prev = env;
		env = env->next;
	}
	return (NULL);
}
