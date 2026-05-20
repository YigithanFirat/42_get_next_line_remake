/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yfirat <yfirat@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 17:33:25 by yfirat            #+#    #+#             */
/*   Updated: 2026/05/21 02:04:53 by yfirat           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <stdlib.h>
# include <unistd.h>

typedef struct s_list
{
	int				eof;
	int				fd;
	char			*line;
	char			*ret;
	ssize_t			bytes;
	char			*buffer;
	int				i;
	int				j;
	char			*str;
	char			*st;
	char			*store;
	struct s_list	*next;
}					t_list;

void	ft_lstadd_back(t_list **lst, t_list *new);
t_list	*ft_lstnew(void *content);
char	*ft_strjoin(char *s1, char *s2);
char	*get_next_line(int fd);
void	ft_lstdelone(t_list *lst, void (*del)(void *));
size_t	ft_strlen(char *s);
char	*ft_strchr(const char *s, int c);

#endif
