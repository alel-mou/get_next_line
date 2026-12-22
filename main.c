#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int	main()
{
	int		fd = open("file.txt", O_RDONLY);
	char	*line = get_next_line(fd);
	printf("%s\n", line);
	close(fd);
	line = get_next_line(fd);
	printf("%s\n", line);
	line = get_next_line(fd);
	printf("%s\n", line);
	return (0);
}