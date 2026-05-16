/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfirat <yfirat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 12:56:18 by yfirat            #+#    #+#             */
/*   Updated: 2026/05/14 13:25:05 by yfirat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_from_file_descriptor(int fd, t_list *node)
{
	node->buffer = malloc(BUFFER_SIZE + 1);
	if (!node->buffer)
		return (ft_strdup(""));
	while (!ft_strchr(node->store, '\n'))
	{
		node->bytes = read(fd, node->buffer, BUFFER_SIZE);
		if (node->bytes == -1)
		{
			free(node->store);
			free(node->buffer);
			return (ft_strdup(""));
		}
		else if (node->bytes == 0)
			break ;
		node->buffer[node->bytes] = '\0';
		node->store = ft_strjoin(node->store, node->store);
	}
	free(node->buffer);
	return (node->store);
}

char	*get_next_line(int fd)
{
	static t_list	*node;

	node->store = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (ft_strdup(""));
	node->store = read_from_file_descriptor(fd, node);
	return (node->line);
}
