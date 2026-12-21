/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alel-mou <alel-mou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 10:55:36 by alel-mou          #+#    #+#             */
/*   Updated: 2026/12/21 17:17:40 by alel-mou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>
#include <string.h>

int	ft_strlen(char *s)
{
	int	len;

	if (!s)
		return (0);
	len = 0;
	while (s[len])
		len++;
	return (len);
}

int	ft_chrpos(char *str, char c)
{
	int	i;

	if (!str)
		return (INT_MIN);
	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (i);
		i++;
	}
	return (INT_MIN);
}

char	*ft_slice(char *s, int start, int end)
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
	else if (end < start || end >= ft_strlen(s))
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

char	*ft_slicef(char *s, int start, int end)
{
	char	*result;

	result = ft_slice(s, start, end);
	if (s)
		free(s);
	if (!result)
		return (NULL);
	return (result);
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*result;
	int		i;
	int		k;

	result = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!result)
		return (NULL);
	k = 0;
	i = 0;
	if (s1)
	{
		while (s1[i])
			result[k++] = s1[i++];
		free(s1);
	}
	i = 0;
	while (s2[i])
		result[k++] = s2[i++];
	result[k] = '\0';
	return (result);
}
