/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   my_env_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/02 18:55:06 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/21 00:57:52 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	clear_env(t_env **my_env)
{
	t_env	*current;
	t_env	*next;

	if (my_env == NULL)
		return ;
	current = *my_env;
	while (current != NULL)
	{
		next = current->next;
		free(current->key);
		free(current->value);
		free(current);
		current = next;
	}
	*my_env = NULL;
}

char	*ft_getenv(t_data *data, char *key)
{
	t_env	*node;

	node = data->env;
	while (node != NULL)
	{
		if (ft_strcmp(node->key, key) == 0)
			return (node->value);
		node = node->next;
	}
	return (NULL);
}

int	exit_stat_cmd(t_data *data)
{
	t_cmd	*cmd;
	pid_t	pid;
	int		status;

	cmd = data->cmd;
	pid = fork();
	if (pid == -1)
	{
		ft_putstr_fd("minishell: fork: Error\n", 2);
		exit(1);
	}
	if (pid == 0)
	{
		free(cmd->args[0]);
		cmd->args[0] = ft_itoa(data->exit_status);
		ft_execve(data, cmd);
		exit(1);
	}
	waitpid(pid, &status, 0);
	status = (status >> 8) & 0xFF;
	exit(status);
}
