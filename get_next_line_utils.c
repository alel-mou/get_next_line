/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alel-mou <alel-mou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:55:36 by alel-mou          #+#    #+#             */
/*   Updated: 2026/12/20 11:50:50 by alel-mou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <limits.h>

int	ft_strlen(char *s)
{
	if (!s)
		return (-1);
	int	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

int	ft_chrpos(char *str, char c)
{
	int	i;

	if (!str)
		return (-1);
	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (i);
		i++;
	}
	return (INT_MIN);
}

char	*ft_slice(char *s, int	start, int	end)
{
	char	*result;
	int		i;

	if (!s)
		return (NULL);
	if (start < 0)
	{
		start = 0;
		end = -1;
	}
	else if (end < start)
		end = ft_strlen(s) - 1;
	result = malloc(end - start + 2);
	if (!result)
		return (NULL);
	i = 0;
	while (s[start] && start <= end)
	{
		result[i] = s[start];
		i++;
		start++;
	}
	result[i] = '\0';
	return (result);
}

char	*ft_fill(char *s)
{
	char	*result;
	int		i;

	result = malloc(ft_strlen(s) + 1);
	if (!result)
		return (NULL);
	i = 0;
	while (s[i])
	{
		result[i] = s[i];
		i++;
	}
	result[i] = '\0';
	return (result);
}

char	*ft_readtobuffer(int fd, char *rem)
{
	char	*buffer;
	int		bytes;

	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes = read(fd, buffer, BUFFER_SIZE);
	if (bytes < 0)
		return (NULL);
	rem = ft_slice(buffer, ft_chrpos(buffer, '\n') + 1, INT_MAX);
	buffer = ft_slice(buffer, 0, ft_chrpos(buffer, '\n'));
}

int	main()
{

	char	*line = ft_readtobuffer(0);
	printf("%s", line);
	return (0);
}

