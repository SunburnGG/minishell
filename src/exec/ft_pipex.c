/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pipex.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 17:13:20 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/26 13:18:57 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_nodes(t_data *data)
{
	int		i;
	t_cmd	*temp;

	if (data == NULL)
		return (0);
	i = 0;
	temp = data->cmd;
	while (temp != NULL)
	{
		temp = temp->next;
		++i;
	}
	return (i);
}

static void	ft_pipex3(t_data *data, t_cmd *cmd, t_pipex *pipex, int id)
{
	pid_t	pid;
	int		flag;

	pid = fork();
	if (pid == -1)
		return (ft_putstr_fd("minishell: fork: Error\n", 2));
	if (pid == 0)
	{
		flag = ft_redir(cmd);
		if (id > 0 && flag != 2)
		{
			dup2(pipex->pfds[id - 1][0], 0);
			close(pipex->pfds[id - 1][0]);
		}
		if (id < pipex->nb_pipes && flag != 1)
		{
			dup2(pipex->pfds[id][1], 1);
			close(pipex->pfds[id][1]);
		}
		close_pipes(pipex->pfds, pipex->nb_pipes, id);
		if (is_builtin(cmd))
			exit (pipe_builtin(data, cmd));
		else
			ft_execve(data, cmd);
	}
}

static int	ft_pipex2(t_data *data, t_pipex *pipex)
{
	int		i;
	int		j;
	int		k;
	int		status;
	t_cmd	*temp;

	i = 0;
	j = -1;
	k = -1;
	temp = data->cmd;
	while (temp != NULL)
	{
		ft_pipex3(data, temp, pipex, i);
		temp = temp->next;
		++i;
	}
	while (++j < pipex->nb_pipes)
	{
		close(pipex->pfds[j][0]);
		close(pipex->pfds[j][1]);
	}
	while (++k <= pipex->nb_pipes)
		wait(&status);
	status = (status >> 8) & 0xFF;
	return (status);
}

void	ft_pipex(t_data *data)
{
	t_pipex	pipex;
	int		status;

	pipex.nb_pipes = (count_nodes(data) - 1);
	pipex.pfds = (create_pipes(pipex.nb_pipes));
	status = ft_pipex2(data, &pipex);
	free_pipes(pipex.pfds, pipex.nb_pipes);
	exit(status);
}
