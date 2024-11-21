/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoll.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/18 16:35:05 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 15:01:21 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	skip_space(const char *str)
{
	int	i;

	i = -1;
	while (str[++i])
		if (!((str[i] >= 10 && str[i] <= 13) || str[i] == ' '))
			return (i);
	return (0);
}

long long	ft_atoll(char *str)
{
	long long	nb;
	int			i;
	int			sign;

	nb = 0;
	i = skip_space(str);
	sign = 1;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
			nb = nb * 10 + str[i] - '0';
		else
			return (0);
		i++;
	}
	if (sign == -1)
		nb = -nb;
	return (nb);
}
