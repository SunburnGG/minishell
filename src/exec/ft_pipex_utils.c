/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pipex_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 12:22:47 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/21 01:17:41 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	**create_pipes(int nb_pipes)
{
	int	i;
	int	**pfds;

	i = 0;
	pfds = malloc(sizeof(int *) * nb_pipes);
	if (!pfds)
		return (NULL);
	while (i < nb_pipes)
	{
		pfds[i] = malloc(sizeof(int) * 2);
		if (!pfds[i])
		{
			free_pipes(pfds, nb_pipes);
			return (NULL);
		}
		if (pipe(pfds[i]) == -1)
		{
			free_pipes(pfds, nb_pipes);
			exit(1);
		}
		++i;
	}
	return (pfds);
}

void	close_pipes(int **pfds, int nb_pipes, int id)
{
	int	i;

	i = 0;
	while (i < nb_pipes)
	{
		if (i != id - 1)
		{
			close(pfds[i][0]);
		}
		if (i != id)
		{
			close(pfds[i][1]);
		}
		++i;
	}
}

void	free_pipes(int **pfds, int nb_pipes)
{
	int	i;

	i = 0;
	while (i < nb_pipes)
	{
		if (pfds[i])
		{
			close(pfds[i][0]);
			close(pfds[i][1]);
			free(pfds[i]);
		}
		++i;
	}
	free(pfds);
}

char	*join_path(char **path, char *cmd)
{
	static int	i = -1;
	char		*path_cmd;
	char		*full_path;

	path_cmd = ft_strjoin("/", cmd);
	while (path[++i] != NULL)
	{
		full_path = ft_strjoin(path[i], path_cmd);
		free(path_cmd);
		return (full_path);
	}
	free(path_cmd);
	return (NULL);
}

t_cmd	*last_cmd(t_cmd *cmd)
{
	t_cmd	*last;

	last = cmd;
	while (last->next != NULL)
		last = last->next;
	return (last);
}
