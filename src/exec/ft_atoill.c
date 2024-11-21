/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoill.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 12:36:53 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 14:11:56 by dkittaya         ###   ########.fr       */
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

double	ft_atod(char *str)
{
	double	nb;
	int		i;
	int		sign;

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
