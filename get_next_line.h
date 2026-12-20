/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alel-mou <alel-mou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:00:12 by alel-mou          #+#    #+#             */
/*   Updated: 2026/12/20 17:01:12 by alel-mou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>

typedef enum e_bool
{
	FALSE,
	TRUE
}		t_bool;

int		ft_strlen(char *s);
int		ft_chrpos(char *str, char c);
char	*ft_slice(char *s, int start, int end);
char	*ft_readtobuffer(int fd, char **rem, t_bool *eof);

#endif