/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 14:01:35 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 14:02:41 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_home(t_data *data)
{
	t_env	*env;

	env = data->env;
	while (env != NULL)
	{
		if (!ft_strcmp("HOME", env->key))
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

int	cd_home(t_data *data)
{
	if (chdir(get_home(data)) != 0)
	{
		ft_putstr_fd("minishell: cd: HOME not set\n", 2);
		return (1);
	}
	return (0);
}
