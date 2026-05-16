/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfirat <yfirat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 13:08:01 by yfirat            #+#    #+#             */
/*   Updated: 2026/05/14 16:25:24 by yfirat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_lstsize(t_list *lst)
{
	int		i;
	t_list	*node;

	i = 0;
	node = lst;
	while (node != NULL)
	{
		node = node->next;
		i++;
	}
	return (i);
}

static void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t	i;

	if (!dest && !src)
		return (NULL);
	if (dest < src)
	{
		i = 0;
		while (i < n)
		{
			((unsigned char *)dest)[i] = ((const unsigned char *)src)[i];
			i++;
		}
	}
	else
	{
		i = n;
		while (i > 0)
		{
			i--;
			((unsigned char *)dest)[i] = ((const unsigned char *)src)[i];
		}
	}
	return (dest);
}

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i])
	{
		if ((unsigned char)s[i] == (unsigned char) c)
			return ((char *)s + i);
		i++;
	}
	if (c == '\0')
		return ((char *)(s + i));
	return (NULL);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s1_length;
	size_t	s2_length;
	char	*sp;

	s1_length = 0;
	s2_length = 0;
	if (!s1 || !s2)
		return (NULL);
	while (s1[s1_length])
		s1_length++;
	while (s2[s2_length])
		s2_length++;
	sp = malloc(s1_length + s2_length +1);
	if (!sp)
		return (NULL);
	ft_memmove(sp, s1, s1_length);
	ft_memmove((char *)sp + s1_length, s2, s2_length);
	sp[s1_length + s2_length] = '\0';
	return (sp);
}

char	*ft_strdup(const char *s)
{
	size_t	s_length;
	size_t	i;
	char	*sp;

	s_length = 0;
	if (!s)
		return (NULL);
	while (s[s_length])
		s_length++;
	sp = (char *)malloc(s_length + 1);
	if (sp == NULL)
		return (NULL);
	i = 0;
	while (s[i] != '\0')
	{
		sp[i] = s[i];
		i++;
	}
	sp[i] = '\0';
	return (sp);
}
