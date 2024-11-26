/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 15:17:35 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/26 13:14:25 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static	int	exp_size(t_data *data)
{
	int		size;
	t_env	*env;

	size = 0;
	env = data->env;
	while (env != NULL)
	{
		++size;
		env = env->next;
	}
	return (size);
}

static	t_env	*exp_swap(t_env *current, t_env *next)
{
	t_env	*temp;

	temp = next->next;
	next->next = current;
	current->next = temp;
	return (next);
}

static void	exp_sort(t_data *data)
{
	int		i;
	int		j;
	int		size;
	t_env	**head;
	t_env	*next;

	i = 0;
	size = exp_size(data);
	while (i <= size)
	{
		head = &(data)->env;
		j = 0;
		while (j < size - i - 1)
		{
			next = (*head)->next;
			if (ft_strcmp((*head)->key, next->key) > 0)
				*head = exp_swap(*head, next);
			head = &(*head)->next;
			++j;
		}
		++i;
	}
}

static void	exp_print(t_data *data)
{
	t_env	*env;

	env = data->env;
	while (env != NULL)
	{
		ft_putstr_fd("declare -x ", 1);
		ft_putstr_fd(env->key, 1);
		if (env->is_exp == false)
		{
			ft_putchar_fd('=', 1);
			ft_putchar_fd('"', 1);
			ft_putstr_fd(env->value, 1);
			ft_putchar_fd('"', 1);
		}
		ft_putchar_fd('\n', 1);
		env = env->next;
	}
	exit(0);
}

void	exp_env(t_data *data)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		ft_putstr_fd("minishell: fork: Error\n", 2);
		return ;
	}
	if (pid == 0)
	{
		ft_redir(data->cmd);
		exp_sort(data);
		exp_print(data);
	}
	else
		wait(NULL);
}
