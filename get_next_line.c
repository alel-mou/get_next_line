/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alel-mou <alel-mou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:55:40 by alel-mou          #+#    #+#             */
/*   Updated: 2026/12/21 16:02:24 by alel-mou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int		read_into_buffer(char **buffer, int fd)
{
	int	bytes;

	*buffer = malloc(BUFFER_SIZE + 1);
	bytes = read(fd, *buffer, BUFFER_SIZE);
	if (bytes < 0)
	{
		free(*buffer);
		return (-1);
	}
	(*buffer)[bytes] = '\0';
	return (bytes);
}

int	main()
{
	int	fd = open("file.txt", O_RDONLY);
	if (fd < 0)
	{
		printf("program terminates with an open file error !!\n");
		return (-1);
	}
	char	*buffer;
	int	n = read_into_buffer(&buffer, fd);
	printf("buffer : %s\n", buffer);
	printf("bytes : %d\n", n);
	return (0);
}