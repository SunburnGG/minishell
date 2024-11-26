/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 13:30:12 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/26 13:13:29 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	true_option(char *arg);
static char	**check_option(char **args, bool *nl);
static void	ft_echo_nl(bool nl);

static int	true_option(char *arg)
{
	int	i;

	i = 0;
	while (arg[i] != '\0')
	{
		if (arg[i] != 'n')
			return (0);
		++i;
	}
	return (1);
}

static char	**check_option(char **args, bool *nl)
{
	while (*args && ft_strncmp(*args, "-n", 2) == 0)
	{
		if (true_option((*args) + 2) == 1)
		{
			*nl = false;
			++args;
		}
		else
			break ;
	}
	return (args);
}

static void	ft_echo_nl(bool nl)
{
	if (nl)
		ft_putchar_fd('\n', 1);
	exit(0);
}

int	ft_echo(t_data *data, t_cmd *cmd)
{
	bool	nl;
	bool	*nl_p;
	char	**args;
	pid_t	pid;
	int		status;

	nl = true;
	nl_p = &nl;
	args = cmd->args + 1;
	args = check_option(args, nl_p);
	pid = fork();
	if (pid == -1)
	{
		ft_putstr_fd("minishell: fork: Error\n", 2);
		return (1);
	}
	if (pid == 0)
	{
		ft_redir(cmd);
		ft_echo2(data, args);
		ft_echo_nl(nl);
	}
	wait(&status);
	status = (status >> 8) & 0xFF;
	return (status);
}
