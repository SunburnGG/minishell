/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exec.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 16:43:20 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/26 13:18:27 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	has_path(char *cmd)
{
	int	i;

	i = 0;
	while (cmd[i] != '\0')
	{
		if (cmd[i] == '/')
			return (1);
		++i;
	}
	return (0);
}

static void	execve_no_env(char *args)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(args, 2);
	ft_putstr_fd(": PATH not set\n", 2);
	exit(1);
}

static void	execve_has_path(t_data *data, t_cmd *cmd)
{
	if (access(cmd->args[0], F_OK) == 0)
	{
		execve(cmd->args[0], cmd->args, data->envp);
		ft_strerror(126, cmd->args[0]);
	}
	ft_strerror(127, cmd->args[0]);
}

void	ft_execve(t_data *data, t_cmd *cmd)
{
	char	*path_env;
	char	**path;
	char	*full_path;

	if (!ft_strcmp(cmd->args[0], "..") || !ft_strcmp(cmd->args[0], "."))
		ft_strerror(127, cmd->args[0]);
	if (has_path(cmd->args[0]) == 1)
		execve_has_path(data, cmd);
	path_env = ft_getenv(data, "PATH");
	if (path_env == NULL)
		execve_no_env(cmd->args[0]);
	path = ft_split(path_env, ':');
	full_path = join_path(path, cmd->args[0]);
	while (full_path != NULL)
	{
		if (access(full_path, F_OK) == 0)
			execve(full_path, cmd->args, data->envp);
		else
		{
			free(full_path);
			full_path = join_path(path, cmd->args[0]);
		}
	}
	ft_strerror(127, cmd->args[0]);
}

void	ft_exec(t_data *data)
{
	t_cmd	*cmd;
	pid_t	pid;
	int		status;

	cmd = data->cmd;
	pid = fork();
	if (pid == -1)
		return (ft_putstr_fd("minishell: fork: Error\n", 2));
	if (pid == 0)
	{
		ft_redir(cmd);
		if (cmd->args[0] == NULL)
			exit(0);
		ft_execve(data, cmd);
	}
	else
	{
		waitpid(pid, &status, 0);
		if (g_signal == 3)
			g_signal = 0;
		status = (status >> 8) & 0xFF;
		exit(status);
	}
}
