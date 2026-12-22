/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alel-mou <alel-mou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:00:12 by alel-mou          #+#    #+#             */
/*   Updated: 2026/12/22 15:23:23 by alel-mou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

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
char	*ft_slicef(char *s, int start, int end);
char	*ft_strjoin(char *s1, char *s2);
char	*ft_free(char **ptr);
char	*ft_free_both(char **ptr1, char **ptr2);
int		read_into_buffer(char **buffer, int fd);
char	*read_next_line(int fd);
char	*get_next_line(int fd);

#endif