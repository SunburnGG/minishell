/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/13 17:53:25 by max               #+#    #+#             */
/*   Updated: 2024/11/26 13:14:54 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_signal;

static void	execution(t_data *data)
{
	pid_t	pid;
	int		status;

	if (!ft_strcmp(data->cmd->args[0], "./minishell"))
		g_signal = 3;
	else
		g_signal = 4;
	pid = fork();
	if (pid == -1)
	{
		ft_putstr_fd("minishell: fork: Error\n", 2);
		return ;
	}
	if (pid == 0)
		runcmd(data);
	else
	{
		waitpid(pid, &status, 0);
		data->exit_status = (status >> 8) & 0xFF;
		clean_all(data);
		g_signal = 0;
	}
}

static void	read_eof(t_data *data)
{
	int	status;

	ft_putstr_fd("exit\n", 1);
	status = data->exit_status;
	exit_clean(data, status);
}

static void	minishell(t_data *data)
{
	char	*line;

	line = readline("minishell > ");
	if (line == NULL)
		read_eof(data);
	if (g_signal != 0)
	{
		sig_chstatus(data);
		g_signal = 0;
	}
	data->line = line;
	add_history(data->line);
	if (!parsing_management(data))
	{
		clean_all(data);
		return ;
	}
	if (count_nodes(data) == 1 && is_builtin(data->cmd))
	{
		runbuilt1(data);
		clean_all(data);
	}
	else
		execution(data);
}

int	main(int ac, char **av, char **envp)
{
	(void)ac;
	(void)av;
	t_data(data) = {0};
	data.env = my_env(envp);
	data.envp = envp;
	data.exit_status = 0;
	g_signal = 0;
	ft_signals();
	while (1)
		minishell(&data);
	return (42);
}
