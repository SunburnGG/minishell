/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/18 13:03:36 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/18 13:03:55 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	getlen(int n)
{
	size_t	i;

	i = 0;
	if (n == -2147483648)
		return (11);
	else if (n == 0)
		i++;
	else if (n < 0)
	{
		n *= -1;
		i++;
	}
	while (n > 0)
	{
		n = n / 10;
		i++;
	}
	return (i);
}

static char	*filltab(int n, size_t len, int sign, char *nb)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		nb[len - i - 1] = (n % 10) + '0';
		n = n / 10;
		i++;
	}
	if (sign == -1)
		nb[0] = '-';
	nb[i] = '\0';
	return (nb);
}

char	*ft_itoa(int n)
{
	char	*nb;
	size_t	len;
	int		sign;

	sign = 1;
	len = getlen(n);
	nb = malloc((len + 1) * sizeof (char));
	if (!nb)
		return (NULL);
	if (n == -2147483648)
	{
		sign = -1;
		nb = filltab(2147483647, len, sign, nb);
		nb[len - 1] = '8';
		return (nb);
	}
	if (n < 0)
	{
		n *= -1;
		sign = -1;
	}
	return (filltab(n, len, sign, nb));
}
