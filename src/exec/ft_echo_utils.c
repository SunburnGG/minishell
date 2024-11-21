/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 16:17:16 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 16:19:41 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_quote(t_data *data)
{
	int		i;
	char	*cmd;

	i = 0;
	cmd = data->line;
	while (cmd[i] != '\0')
	{
		if (cmd[i] == '\'')
			return (1);
		++i;
	}
	return (0);
}

static void	check_exp(t_data *data, char **args)
{
	int	i;

	i = -1;
	while ((*args)[++i] != '\0')
	{
		if ((*args)[i] == '\b' && (*args)[i + 1] == '\0')
			++i;
		if ((*args)[i] == '$')
		{
			if ((*args)[i + 1] == '?' && check_quote(data) == 0)
			{
				ft_putnbr_fd(data->exit_status, 1);
				++i;
			}
			else
				ft_putchar_fd((*args)[i], 1);
		}
		else
			ft_putchar_fd((*args)[i], 1);
	}
}

void	ft_echo2(t_data *data, char **args)
{
	while (*args)
	{
		check_exp(data, args);
		if (*(args + 1))
			ft_putchar_fd(' ', 1);
		++args;
	}
}
