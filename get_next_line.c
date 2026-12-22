/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alel-mou <alel-mou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:55:40 by alel-mou          #+#    #+#             */
/*   Updated: 2026/12/22 09:34:09 by alel-mou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_free(char **ptr)
{
	free(*ptr);
	*ptr = NULL;
	return (NULL);
}

char	*ft_free_both(char **ptr1, char **ptr2)
{
	ft_free(ptr1);
	return (ft_free(ptr2));
}

int	read_into_buffer(char **buffer, int fd)
{
	int	bytes;

	*buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!*buffer)
		return (-1);
	bytes = read(fd, *buffer, BUFFER_SIZE);
	if (bytes < 0)
	{
		free(*buffer);
		return (-1);
	}
	(*buffer)[bytes] = '\0';
	return (bytes);
}

char	*read_next_line(int fd)
{
	static char	*rem;
	char		*line;
	int			bytes;

	line = NULL;
	bytes = 1;
	while ((!rem || ft_chrpos(rem, '\n') < 0) && bytes > 0)
	{
		bytes = read_into_buffer(&line, fd);
		if (bytes < 0)
			return (ft_free(&rem));
		rem = ft_strjoin(rem, line);
		if (!rem)
			return (NULL);
	}
	line = ft_slice(rem, 0, ft_chrpos(rem, '\n'));
	if (!line)
		return (ft_free(&rem));
	rem = ft_slicef(rem, ft_chrpos(rem, '\n') + 1, INT_MAX);
	if (!rem)
		return (ft_free(&line));
	if (!*line && !*rem)
		return (ft_free_both(&line, &rem));
	return (line);
}

char	*get_next_line(int fd)
{
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	return (read_next_line(fd));
}
