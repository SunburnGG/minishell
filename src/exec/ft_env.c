/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 13:19:23 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/26 13:19:07 by dkittaya         ###   ########.fr       */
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

static void	env_print(char *key, char *value)
{
	ft_putstr_fd(key, 1);
	ft_putstr_fd("=", 1);
	ft_putstr_fd(value, 1);
	ft_putstr_fd("\n", 1);
}

int	ft_env(t_data *data)
{
	t_env	*env;
	pid_t	pid;

	if (env_error(data) == 1)
		return (1);
	env = data->env;
	pid = fork();
	if (pid == -1)
	{
		ft_putstr_fd("minishell: fork: Error\n", 2);
		return (1);
	}
	if (pid == 0)
	{
		ft_redir(data->cmd);
		while (env != NULL)
		{
			if (env->is_exp == false)
				env_print(env->key, env->value);
			env = env->next;
		}
		exit(0);
	}
	wait(NULL);
	return (0);
}
