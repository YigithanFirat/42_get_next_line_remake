/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfirat <yfirat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 12:56:18 by yfirat            #+#    #+#             */
/*   Updated: 2026/05/23 08:52:03 by yfirat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_from_file_descriptor(int fd, t_list *node)
{
	node->buffer = malloc(BUFFER_SIZE + 1);
	if (!node->buffer)
		return (free(node->store), NULL);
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
		if (!node->store)
			return (free(node->buffer), NULL);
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
	while (node->store[node->i] && node->store[node->i] != '\n')
		node->i++;
	if (node->store[node->i] == '\n')
		node->str = malloc(node->i + 2);
	else
		node->str = malloc(node->i + 1);
	if (!node->str)
		return (NULL);
	node->j = 0;
	while (node->j < node->i)
	{
		node->str[node->j] = node->store[node->j];
		node->j++;
	}
	if (node->store[node->i] == '\n')
	{
		node->str[node->j] = '\n';
		node->j++;
	}
	node->str[node->j] = '\0';
	return (node->str);
}

static char	*update_buffer(t_list *node)
{
	node->i = 0;
	if (!node->store)
		return (NULL);
	while (node->store[node->i] && (node->store[node->i]) != '\n')
		node->i++;
	if (!node->store[node->i])
	{
		free(node->store);
		return (NULL);
	}
	node->st = malloc(ft_strlen(node->store) - node->i);
	if (!node->st)
		return (free(node->store), NULL);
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
		initialized(node);
	}
	node->store = read_from_file_descriptor(fd, node);
	if (!node->store || node->store[0] == '\0')
		return (free_all(&node));
	node->line = get_line(node);
	if (!node->line)
		return (free_all(&node));
	node->store = update_buffer(node);
	return (node->line);
}
