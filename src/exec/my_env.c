/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   my_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/02 17:23:26 by dkittaya          #+#    #+#             */
/*   Updated: 2024/10/30 13:56:10 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_env	*create_env(t_env *my_env, char **envp);
static void		write_env(t_env *node, char *var);

t_env	*my_env(char **envp)
{
	t_env	*my_env;

	my_env = NULL;
	my_env = create_env(my_env, envp);
	return (my_env);
}

static t_env	*create_env(t_env *my_env, char **envp)
{
	int	i;

	if (*envp == NULL)
		return (NULL);
	i = 0;
	while (envp[i] != NULL)
	{
		add_env(&my_env, new_env(envp[i]));
		++i;
	}
	return (my_env);
}

void	add_env(t_env **my_env, t_env *new)
{
	t_env	*tmp;

	tmp = *my_env;
	if (!new)
		return ;
	if (!tmp)
	{
		*my_env = new;
		return ;
	}
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = new;
}

t_env	*new_env(char *var)
{
	int		i;
	int		j;
	t_env	*node;

	i = 0;
	j = 0;
	node = malloc(sizeof(t_env));
	while (var[i] != '=' && var[i])
		++i;
	node->key = malloc(1 + i * sizeof(char));
	if (!node->key)
		exit(1);
	++i;
	while (var[i] != '\0' && var[i])
	{
		++i;
		++j;
	}
	node->value = malloc(1 + j * sizeof(char));
	if (!node->value)
		exit(1);
	write_env(node, var);
	return (node);
}

static void	write_env(t_env *node, char *var)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (var[i] != '=' && var[i])
	{
		node->key[i] = var[i];
		++i;
	}
	node->key[i] = '\0';
	++i;
	while (var[i] != '\0' && var[i])
	{
		node->value[j] = var[i];
		++i;
		++j;
	}
	node->value[j] = '\0';
	node->is_exp = false;
	node->next = NULL;
}
