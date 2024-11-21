/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/16 14:18:15 by dkittaya          #+#    #+#             */
/*   Updated: 2024/11/19 16:06:57 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(char *s, char c)
{
	size_t	i;
	size_t	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != c && (s[i + 1] == c || s[i + 1] == '\0'))
			count++;
		i++;
	}
	return (count);
}

static char	**free_tab(char **tab, size_t words)
{
	size_t	i;

	i = 0;
	while (i < words)
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	return (NULL);
}

static char	**get_tab(char *s, char c, size_t words)
{
	int		i;
	int		j;
	int		count;
	char	**tab;

	i = 0;
	j = 0;
	count = 1;
	tab = malloc((words + 1) * sizeof (char *));
	if (!tab)
		return (NULL);
	while (s[i])
	{
		if (s[i] != c && (s[i + 1] == c || s[i + 1] == '\0'))
		{
			tab[j] = malloc((count + 1) * sizeof (char));
			if (!tab[j++])
				return (free_tab(tab, words));
			count = 1;
		}
		else if (s[i] != c)
			count++;
		i++;
	}
	return (tab);
}

static char	**fill_tab(char *s, char c, char **tab, size_t words)
{
	size_t	i;
	size_t	j;
	size_t	k;

	i = 0;
	j = 0;
	k = 0;
	while (s[i])
	{
		if (j == words + 1)
			return (tab);
		else if (s[i] != c && (s[i + 1] == c || s[i + 1] == '\0'))
		{
			tab[j][k] = s[i];
			tab[j][k + 1] = '\0';
			j++;
			k = 0;
		}
		else if (s[i] != c)
			tab[j][k++] = s[i];
		i++;
	}
	return (tab);
}

char	**ft_split(char *s, char c)
{
	char	**tab;
	size_t	words;

	if (!s)
		return (NULL);
	words = count_words(s, c);
	tab = get_tab(s, c, words);
	if (!tab)
		return (NULL);
	tab = fill_tab(s, c, tab, words);
	tab[words] = NULL;
	return (tab);
}
