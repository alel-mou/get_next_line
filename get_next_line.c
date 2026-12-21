/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alel-mou <alel-mou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:55:40 by alel-mou          #+#    #+#             */
/*   Updated: 2026/12/21 18:34:41 by alel-mou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int		read_into_buffer(char **buffer, int fd)
{
	int	bytes;

	if (*buffer)
		free(*buffer);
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

char	*get_next_line(int fd)
{
	static char	*rem;
	char		*line;
	int			bytes;

	line = NULL;
	while ((!rem || ft_chrpos(rem, '\n') < 0) && bytes > 0)
	{
		bytes = read_into_buffer(&line, fd);
		if (bytes < 0)
			return (NULL);
		rem = ft_strjoin(rem, line);
		if (!rem)
		{
			free(line);
			return (NULL);
		}
	}
	line = ft_slice(rem, 0, ft_chrpos(rem, '\n'));
	rem = ft_slicef(rem, ft_chrpos(rem, '\n') + 1, INT_MAX);
	if (!rem || (!*rem && !*line))
	{
		free(line);
		return (NULL);
	}
	return (line);
}

int	main()
{
	int	fd = open("file.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("program terminates with an open file error !!\n");
		return (-1);
	}
	char	*line = get_next_line(fd);
	printf("%s\n", line);
	line = get_next_line(fd);
	printf("%s\n", line);
	line = get_next_line(fd);
	printf("%s\n", line);
	line = get_next_line(fd);
	printf("%s\n", line);
	line = get_next_line(fd);
	printf("%s\n", line);
	return (0);
}