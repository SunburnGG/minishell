/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cd.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 13:34:08 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 14:03:18 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_args(char **args)
{
	int	i;

	i = 0;
	while (args[i] != NULL)
		++i;
	if (i > 2)
		return (0);
	return (1);
}

static void	cd_update_env(t_data *data)
{
	char	path[PATH_MAX];
	char	*temp;

	if (!key_exists(data, "OLDPWD"))
	{
		temp = ft_strjoin("OLDPWD=", getcwd(path, PATH_MAX));
		add_env(&data->env, new_env(temp));
		free(temp);
	}
	else
	{
		temp = ft_strjoin("OLDPWD=", getcwd(path, PATH_MAX));
		exp_chvalue(data, temp, 1);
		free(temp);
	}
	if (!key_exists(data, "PWD"))
		add_env(&data->env, new_env(getcwd(path, PATH_MAX)));
}

static int	cd_dir_exists(char *args)
{
	if (access(args, F_OK) != 0)
	{
		ft_putstr_fd("minishell: cd: ", 2);
		ft_putstr_fd(args, 2);
		ft_putstr_fd(": No such file or directory\n", 2);
		return (1);
	}
	return (0);
}

static int	cd_chdir(t_data *data, char *args)
{
	char	path[PATH_MAX];
	char	*temp;

	if (chdir(args) != 0)
	{
		ft_putstr_fd("minishell: cd: Error\n", 2);
		return (1);
	}
	temp = ft_strjoin("PWD=", getcwd(path, PATH_MAX));
	exp_chvalue(data, temp, 1);
	free(temp);
	return (0);
}

int	ft_cd(t_data *data)
{
	t_cmd	*cmd;
	char	**args;

	cmd = data->cmd;
	if (check_args(cmd->args) == 0)
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		return (1);
	}
	args = cmd->args + 1;
	cd_update_env(data);
	if (*args == NULL)
	{
		if (cd_home(data) == 1)
			return (1);
		return (0);
	}
	if (cd_dir_exists(*args) == 1)
		return (1);
	if (cd_chdir(data, *args) == 1)
		return (1);
	return (0);
}
