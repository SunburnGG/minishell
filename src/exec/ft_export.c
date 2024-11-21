/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/04 22:22:51 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 15:46:39 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	exp_syntax(char *arg)
{
	int	i;

	if (is_digit(arg[0]) || arg[0] == '=')
		return (1);
	i = 0;
	while (arg[i] != '=' && arg[i])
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

static void	exp_print_err(char *arg)
{
	ft_putstr_fd("minishell: export: ", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd(": not a valid identifier\n", 2);
}

static int	exp_arg(char *arg)
{
	int	i;

	i = 0;
	while (arg[i] != '\0')
	{
		if (arg[i] == '=')
			return (1);
		++i;
	}
	return (0);
}

static t_env	*new_exp(char *var)
{
	int		i;
	t_env	*node;

	i = 0;
	node = malloc(sizeof(t_env));
	while (var[i] != '\0')
		++i;
	node->key = malloc(i + 1);
	if (!node->key)
		exit(1);
	node->value = malloc(1);
	if (!node->value)
		exit(1);
	i = 0;
	while (var[i] != '\0')
	{
		node->key[i] = var[i];
		++i;
	}
	node->key[i] = '\0';
	node->value[0] = '\0';
	node->is_exp = true;
	node->next = NULL;
	return (node);
}

int	ft_export(t_data *data)
{
	t_cmd	*cmd;
	int		has_value;

	cmd = data->cmd;
	if (cmd->args[1] == NULL)
	{
		exp_env(data);
		return (0);
	}
	if (exp_syntax(cmd->args[1]) != 0)
	{
		exp_print_err(cmd->args[1]);
		return (1);
	}
	has_value = exp_arg(cmd->args[1]);
	if (!key_exists(data, cmd->args[1]))
	{
		if (has_value)
			add_env(&data->env, new_env(cmd->args[1]));
		else
			add_env(&data->env, new_exp(cmd->args[1]));
	}
	else
		exp_chvalue(data, cmd->args[1], has_value);
	return (0);
}
