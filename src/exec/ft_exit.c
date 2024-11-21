/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 12:05:57 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/20 13:44:17 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	check_nb_args(char **args)
{
	int	i;

	i = 0;
	while (args[i] != NULL)
		++i;
	if (i > 2)
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		exit (1);
	}
}

static int	check_args(char *str)
{
	int				i;
	double			nb;

	i = 0;
	while (str[i] != '\0')
	{
		if (is_digit(str[i]) == 0 && str[i] != '-' && str[i] != '+')
			return (0);
		++i;
	}
	nb = ft_atod(str);
	if (nb > (double)LLONG_MAX || nb < (double)LLONG_MIN)
		return (0);
	return (1);
}

static void	exit_print_err(char *arg)
{
	ft_putstr_fd("minishell: exit: ", 2);
	ft_putstr_fd(arg, 2);
	ft_putstr_fd(": numeric argument required\n", 2);
}

void	exit_clean(t_data *data, int status)
{
	clean_all(data);
	clear_env(&data->env);
	rl_clear_history();
	exit(status);
}

void	ft_exit(t_data *data)
{
	t_cmd		*cmd;
	long long	status;

	cmd = data->cmd;
	status = data->exit_status;
	check_nb_args(cmd->args);
	if (cmd->args[1] == NULL)
		exit_clean(data, status);
	else
	{
		if (check_args(cmd->args[1]) == 0)
		{
			exit_print_err(cmd->args[1]);
			exit_clean(data, 2);
		}
		status = ft_atoll(cmd->args[1]);
		status %= 256;
		exit_clean(data, status);
	}
}
