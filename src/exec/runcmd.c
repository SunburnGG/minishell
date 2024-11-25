/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   runcmd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/19 13:19:19 by dkittaya          #+#    #+#             */
/*   Updated: 2024/06/19 13:19:34 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handler(int signo)
{
	if (signo == SIGINT && g_signal == 4)
	{
		ft_putchar_fd('\n', 1);
		exit(130);
	}
	else if (signo == SIGQUIT && g_signal == 4)
	{
		ft_putstr_fd("Quit (core dumped)\n", 2);
		exit(131);
	}
}

static void	here_chsig(t_data *data)
{
	t_cmd	*cmd;
	t_redir	*redir;

	cmd = data->cmd;
	redir = cmd->redir;
	while (redir != NULL)
	{
		if (redir->type == HEREDOC)
		{
			g_signal = 2;
			return ;
		}
		redir = redir->next;
	}
}

void	runcmd(t_data *data)
{
	signal(SIGINT, handler);
	signal(SIGQUIT, handler);
	here_chsig(data);
	if (data->cmd->args == NULL)
		return ;
	if (!ft_strcmp(data->cmd->args[0], "$?"))
		exit_stat_cmd(data);
	if (count_nodes(data) > 1)
		ft_pipex(data);
	else
		ft_exec(data);
}

void	runbuilt1(t_data *data)
{
	t_cmd	*cmd;

	cmd = data->cmd;
	if (!ft_strcmp(cmd->args[0], "exit"))
		ft_exit(data);
	else if (!ft_strcmp(cmd->args[0], "echo"))
		data->exit_status = ft_echo(data, cmd);
	else if (!ft_strcmp(cmd->args[0], "cd"))
		data->exit_status = ft_cd(data);
	else if (!ft_strcmp(cmd->args[0], "pwd"))
		data->exit_status = ft_pwd(data);
	else if (!ft_strcmp(cmd->args[0], "env"))
		data->exit_status = ft_env(data);
	else if (!ft_strcmp(cmd->args[0], "export"))
		data->exit_status = ft_export(data);
	else if (!ft_strcmp(cmd->args[0], "unset"))
		data->exit_status = ft_unset(data);
}

int	pipe_builtin(t_data *data, t_cmd *cmd)
{
	if (!ft_strcmp(cmd->args[0], "exit"))
	{
		clean_all(data);
		clear_env(&data->env);
		exit(0);
	}
	else if (!ft_strcmp(cmd->args[0], "$?"))
		exit_stat_cmd(data);
	else if (!ft_strcmp(cmd->args[0], "cd"))
		return (ft_cd(data));
	else if (!ft_strcmp(cmd->args[0], "echo"))
		return (ft_echo(data, cmd));
	else if (!ft_strcmp(cmd->args[0], "pwd"))
		return (ft_pwd(data));
	else if (!ft_strcmp(cmd->args[0], "env"))
		return (ft_env(data));
	else if (!ft_strcmp(cmd->args[0], "export"))
		return (ft_export(data));
	else if (!ft_strcmp(cmd->args[0], "unset"))
		return (ft_unset(data));
	clean_all(data);
	return (0);
}
