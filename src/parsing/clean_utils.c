/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/14 23:59:26 by max               #+#    #+#             */
/*   Updated: 2024/11/19 17:21:09 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	clean_args(char **args)
{
	int	i;

	if (args == NULL)
		return ;
	i = 0;
	while (args[i])
	{
		free(args[i]);
		args[i] = NULL;
		i++;
	}
	free(args);
	args = NULL;
}

void	clean_env(t_data *data)
{
	int	i;

	if (!data->shell_env)
		return ;
	i = 0;
	while (data->shell_env[i])
	{
		free(data->shell_env[i]);
		data->shell_env[i++] = NULL;
	}
	free(data->shell_env);
	data->shell_env = NULL;
}

void	clean_new_and_old_token_lst(t_tokens **new, t_tokens **old)
{
	clean_token_lst(new);
	clean_token_lst(old);
}
