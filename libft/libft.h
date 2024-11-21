/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dkittaya <dkittaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 07:41:27 by mmauchre          #+#    #+#             */
/*   Updated: 2024/11/19 23:02:44 by dkittaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <stdbool.h>
# include <stdlib.h>
# include <limits.h>

char	*ft_strdup(char *s);
int		ft_strlen(char *str);
bool	is_space(char c);
bool	ft_isalpha(char c);
bool	ft_isdigit(char c);
bool	is_alnum_(char c);
bool	isalpha_(char c);
int		ft_strncmp(char *s1, char *s2, int n);
void	*ft_calloc(size_t nmemb, size_t size);
void	ft_bzero(void *s, size_t n);
char	*ft_itoa(int n);
char	*ft_illtoa(int long long n);
char	**ft_split(char *s, char c);
void	*free_split(char **split);
int		ft_strcmp(char *s1, char *s2);

#endif
