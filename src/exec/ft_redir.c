/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_redir.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/25 17:01:07 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/25 17:52:58 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_signal;

static int	has_quotes(char *content)
{
	int	i;

	i = 0;
	while (content[i] != '\0')
	{
		if (content[i] == '\'' || content[i] == '"')
			return (1);
		++i;
	}
	return (0);
}

static char	*check_content(char *content)
{
	int		i;
	char	**split;
	char	*temp;

	i = -1;
	split = ft_split(content, '"');
	if (split[0] && split[1] == NULL)
	{
		temp = ft_strdup(split[0]);
		free_split(split);
		free(content);
		return (temp);
	}
	temp = NULL;
	free(content);
	while (split[++i] != NULL)
	{
		content = ft_strjoin(temp, split[i]);
		if (temp)
			free(temp);
		temp = ft_strdup(content);
		free(content);
	}
	return (temp);
}

static int	ft_redir2(t_redir *redir)
{
	t_rtype	type;
	char	*file;

	if (redir == NULL)
		return (0);
	type = redir->type;
	file = redir->content;
	if (type == INFILE)
	{
		ft_redirin(file);
		return (2);
	}
	else if (type == HEREDOC)
	{
		g_signal = 2;
		ft_heredoc(file);
		unlink(".here.tmp");
		return (2);
	}
	else if (type == OUTFILE)
		ft_redirout1(file);
	else if (type == APPEND)
		ft_redirout2(file);
	return (1);
}

int	ft_redir(t_cmd *cmd)
{
	int		ret;
	t_redir	*current;

	ret = 0;
	current = cmd->redir;
	while (current != NULL)
	{
		if (has_quotes(current->content) == 1)
			current->content = check_content(current->content);
		ret = ft_redir2(current);
		current = current->next;
	}
	return (ret);
}
