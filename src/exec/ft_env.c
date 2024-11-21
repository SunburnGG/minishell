/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 13:19:23 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 14:07:10 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_env(t_data *data)
{
	t_env	*env;
	pid_t	pid;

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
	else
		wait(NULL);
	return (0);
}
