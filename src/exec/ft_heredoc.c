/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_heredoc.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/01 20:22:27 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/25 19:01:02 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_signal;

static void	handler(int signo)
{
	if (signo == SIGINT && g_signal == 2)
	{
		ft_putstr_fd("\n", 1);
		unlink(".here.tmp");
		exit(130);
	}
	else if (signo == SIGQUIT && g_signal == 2)
	{
		rl_on_new_line();
		rl_redisplay();
		ft_putstr_fd("  \b\b", 1);
	}
}

static void	here_signals(void)
{
	signal(SIGINT, &handler);
	signal(SIGQUIT, &handler);
}

static void	here_eof(char *end)
{
	unlink(".here.tmp");
	ft_putstr_fd("minishell: warning: here-document ", 1);
	ft_putstr_fd("delimited by end-of-file (wanted \'", 1);
	ft_putstr_fd(end, 1);
	ft_putstr_fd("\')\n", 1);
	exit(0);
}

void	ft_heredoc(char *end)
{
	char				*line;
	int					fd;
	int					flag;

	here_signals();
	fd = open(".here.tmp", O_RDWR | O_CREAT | O_APPEND, 0777);
	if (fd == -1)
		exit(1);
	while (1)
	{
		flag = 1;
		line = readline("> ");
		if (line == NULL)
			here_eof(end);
		if (ft_strcmp(line, end) == 0)
			break ;
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
		free(line);
		flag = 0;
	}
	close(fd);
	if (flag)
		free(line);
	ft_redirin(".here.tmp");
}
