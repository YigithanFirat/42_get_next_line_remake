/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfirat <yfirat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 12:56:18 by yfirat            #+#    #+#             */
/*   Updated: 2026/05/18 13:06:30 by yfirat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_from_file_descriptor(int fd, t_list *node)
{
	node->buffer = malloc(BUFFER_SIZE + 1);
	if (!node->buffer)
		return (ft_strdup(""));
	while (!(ft_strchr(node->store, '\n')))
	{
		if (node->store[0] == '\0')
			return (ft_strdup(""));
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
		node->store = ft_strjoin(node->store, node->buffer);
	}
	free(node->buffer);
	return (node->store);
}

static char	*get_line(t_list *node)
{
	node->i = 0;
	if (!node->store)
		return (ft_strdup(""));
	while (node->store[node->i] && node->store[node->i] != '\n')
		node->i++;
	node->str = malloc(node->i + 2);
	if (!node->str)
		return (ft_strdup(""));
	node->i = 0;
	while (node->store[node->i] && node->store[node->i] != '\n')
	{
		node->str[node->i] = node->store[node->i];
		node->i++;
	}
	if (node->store[node->i] == '\n')
	{
		node->str[node->i] = '\n';
		node->i++;
	}
	node->str[node->i] = '\0';
	return (node->str);
}

static char	*update_buffer(t_list *node)
{
	node->i = 0;
	if (!node->store)
		return (ft_strdup(""));
	while (node->store[node->i] && node->store[node->i] != '\n')
		node->i++;
	node->str = malloc(ft_strlen(node->store) - node->i + 1);
	if (!node->str)
		return (ft_strdup(""));
	if (node->store[node->i] == '\n')
		node->i++;
	node->j = 0;
	while (node->store[node->i])
	{
		node->str[node->j] = node->store[node->i];
		node->i++;
		node->j++;
	}
	if (node->store[node->i] == '\0')
	{
		node->str[node->j] = '\0';
		node->i++;
		node->j++;
	}
	free(node->store);
	return (node->str);
}

char	*get_next_line(int fd)
{
	static t_list	*node;

	node = malloc(sizeof(t_list));
	if (!node)
		return (ft_strdup(""));
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (ft_strdup(""));
	node->store = read_from_file_descriptor(fd, node);
	if (!node->store)
		return (ft_strdup(""));
	node->line = get_line(node);
	node->store = update_buffer(node);
	return (node->line);
}
