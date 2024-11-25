/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 13:19:23 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/25 13:54:20 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	env_error(t_data *data)
{
	if (data->cmd->args[1] != NULL)
	{
		ft_putstr_fd("minishell: env: Too many arguments.\n", 2);
		return (1);
	}
	return (0);
}

int	ft_env(t_data *data)
{
	t_env	*env;
	pid_t	pid;

	if (env_error(data) == 1)
		return (1);
	env = data->env;
	pid = fork();
	if (pid == 0)
	{
		ft_redir(data->cmd);
		while (env != NULL)
		{
			if (env->is_exp == false)
			{
				ft_putstr_fd(env->key, 1);
				ft_putstr_fd("=", 1);
				ft_putstr_fd(env->value, 1);
				ft_putstr_fd("\n", 1);
			}
			env = env->next;
		}
		exit(0);
	}
	wait(NULL);
	return (0);
}
