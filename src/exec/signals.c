/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/31 12:01:40 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/20 13:46:17 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_signal;

void	sig_chstatus(t_data *data)
{
	if (g_signal == 0)
		return ;
	if (g_signal == 1)
		data->exit_status = 130;
	else if (g_signal == 2)
		data->exit_status = 0;
	g_signal = 0;
}

static void	sigint(void)
{
	rl_on_new_line();
	rl_redisplay();
	ft_putstr_fd("^C  \n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

static void	sigquit(void)
{
	rl_on_new_line();
	rl_redisplay();
	ft_putstr_fd("  \b\b", 1);
}

static void	handle_signal(int signo)
{
	if (signo == SIGINT && g_signal != 3)
	{
		if (g_signal != 4)
			sigint();
		g_signal = 1;
	}
	else if (signo == SIGQUIT && g_signal != 3)
	{
		if (g_signal != 4)
			sigquit();
		g_signal = 2;
	}
}

void	ft_signals(void)
{
	signal(SIGINT, handle_signal);
	signal(SIGQUIT, handle_signal);
}
