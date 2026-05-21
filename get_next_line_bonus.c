/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfirat <yfirat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 19:53:28 by yfirat            #+#    #+#             */
/*   Updated: 2026/05/22 02:20:57 by yfirat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_from_file_descriptor(int fd, t_list *node)
{
	node->buffer = malloc(BUFFER_SIZE + 1);
	if (!node->buffer)
		return (NULL);
	while (!node->store || !ft_strchr(node->store, '\n'))
	{
		node->bytes = read(fd, node->buffer, BUFFER_SIZE);
		if (node->bytes == -1)
		{
			free(node->store);
			node->store = NULL;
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
	if (!node->store)
		return (NULL);
	if (node->store[0] == '\0')
		return (NULL);
	while (node->store[node->i] && node->store[node->i] != '\n')
		node->i++;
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
		return (NULL);
	while (node->store[node->i] && (node->store[node->i]) != '\n')
		node->i++;
	if (node->store[node->i] == '\0')
	{
		free(node->store);
		return (NULL);
	}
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
	static t_list	*head;
	t_list			*curr;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	curr = head;
	while (curr && curr->fd != fd)
		curr = curr->next;
	if (!curr)
	{
		curr = malloc(sizeof(t_list));
		if (!curr)
			return (NULL);
		curr->fd = fd;
		curr->store = NULL;
		curr->next = head;
		head = curr;
	}
	curr->eof = 0;
	curr->store = read_from_file_descriptor(fd, curr);
	if (!curr->store || curr->store[0] == '\0')
		return (NULL);
	curr->line = get_line(curr);
	curr->store = update_buffer(curr);
	return (free(curr->store), free(curr->line), curr->line);
}
