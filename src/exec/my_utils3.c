/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   my_utils3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 16:14:15 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 16:14:47 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_putchar_fd(char c, int fd)
{
	if (c == '\0' || !c)
		return ;
	write(fd, &c, 1);
}

void	ft_putstr_fd(char *str, int fd)
{
	int	i;

	if (str == NULL)
		return ;
	i = -1;
	while (str[++i] != '\0')
		ft_putchar_fd(str[i], fd);
}

void	ft_putnbr_fd(long n, int fd)
{
	if (n < 0)
	{
		ft_putchar_fd('-', fd);
		return (ft_putnbr_fd(-n, fd));
	}
	if (n < 10)
		return (ft_putchar_fd((n + '0'), fd));
	else
	{
		ft_putnbr_fd(n / 10, fd);
		return (ft_putnbr_fd(n % 10, fd));
	}
}
