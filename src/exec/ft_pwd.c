/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pwd.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 14:06:28 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/26 13:14:39 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_pwd(t_data *data)
{
	pid_t	pid;
	int		status;
	char	path[PATH_MAX];

	pid = fork();
	if (pid == -1)
	{
		ft_putstr_fd("minishell: fork: Error\n", 2);
		return (1);
	}
	if (pid == 0)
	{
		ft_redir(data->cmd);
		if (getcwd(path, PATH_MAX) == NULL)
		{
			ft_putstr_fd("minishell: pwd: Error\n", 2);
			exit(1);
		}
		ft_putstr_fd(path, 1);
		ft_putchar_fd('\n', 1);
		exit(0);
	}
	waitpid(pid, &status, 0);
	status = (status >> 8) & 0xFF;
	return (status);
}
