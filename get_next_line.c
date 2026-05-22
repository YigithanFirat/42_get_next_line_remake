/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfirat <yfirat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 12:56:18 by yfirat            #+#    #+#             */
/*   Updated: 2026/05/22 21:23:57 by yfirat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_from_file_descriptor(int fd, t_list *node)
{
	node->buffer = malloc(BUFFER_SIZE + 1);
	if (!node->buffer)
		return (NULL);
	while (!(ft_strchr(node->store, '\n')))
	{
		node->bytes = read(fd, node->buffer, BUFFER_SIZE);
		if (node->bytes == -1)
		{
			free(node->store);
			free(node->buffer);
			return (NULL);
		}
		else if (node->bytes == 0)
			node->eof = 1;
		if (node->eof == 1)
			break ;
		node->buffer[node->bytes] = '\0';
		node->store = ft_strjoin(node->store, node->buffer);
		node->eof = 0;
	}
	free(node->buffer);
	return (node->store);
}

static char	*get_line(t_list *node)
{
	node->i = 0;
	if (!node->store || node->store[0] == '\0')
		return (NULL);
	if (node->str)
		node->i = (node->str - node->store) + 1;
	else
		node->i = ft_strlen(node->store);
	node->str = malloc(node->i + 2);
	if (!node->str)
		return (NULL);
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
	{
		free(node->store);
		return (NULL);
	}
	while (node->store[node->i] && (node->store[node->i]) != '\n')
		node->i++;
	node->st = malloc(ft_strlen(node->store) - node->i + 1);
	if (!node->st)
		return (NULL);
	if (node->store[node->i] == '\n')
		node->i++;
	node->j = 0;
	while (node->store[node->i])
	{
		node->st[node->j] = node->store[node->i];
		node->i++;
		node->j++;
	}
	node->st[node->j] = '\0';
	free(node->store);
	return (node->st);
}

char	*get_next_line(int fd)
{
	static t_list	*node;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!node)
	{
		node = malloc(sizeof(t_list));
		if (!node)
			return (NULL);
		node->store = NULL;
	}
	node->eof = 0;
	node->store = read_from_file_descriptor(fd, node);
	if (!node->store)
		return (NULL);
	if (node->store[0] == '\0')
	{
		free(node->store);
		free(node);
		return (NULL);
	}
	node->line = get_line(node);
	node->store = update_buffer(node);
	return (node->line);
}
