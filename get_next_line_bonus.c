/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfirat <yfirat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 17:35:42 by yfirat            #+#    #+#             */
/*   Updated: 2026/05/18 21:47:54 by yfirat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfirat <yfirat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/14 12:56:18 by yfirat            #+#    #+#             */
/*   Updated: 2026/05/18 17:30:29 by yfirat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*read_from_file_descriptor_bonus(int fd, t_list *node)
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
		{
			node->eof = 1;
			break ;
		}
		node->buffer[node->bytes] = '\0';
		node->store = ft_strjoin(node->store, node->buffer);
		node->eof = 0;
	}
	free(node->buffer);
	return (node->store);
}

static char	*get_line_bonus(t_list *node)
{
	node->i = 0;
	if (!node->store)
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

static char	*update_buffer_bonus(t_list *node)
{
	node->i = 0;
	if (!node->store)
		return (NULL);
	while (node->store[node->i] && node->store[node->i] != '\n')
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

char	*get_next_line_bonus(int fd)
{
	static t_list	*node;

	if ((fd < 0 || fd > FD_SETSIZE) && BUFFER_SIZE <= 0)
		return (NULL);
	if (!node)
	{
		node = malloc(sizeof(t_list));
		if (!node)
			return (NULL);
		node->store = NULL;
	}
	node->eof = 0;
	node->store = read_from_file_descriptor_bonus(fd, node);
	if (!node->store)
		return (NULL);
	if (node->store[0] == '\0')
	{
		free(node->store);
		free(node);
		return (NULL);
	}
	node->line = get_line_bonus(node);
	node->store = update_buffer_bonus(node);
	return (node->line);
}
