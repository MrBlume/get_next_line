/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blume <blume@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:47:01 by blume             #+#    #+#             */
/*   Updated: 2026/12/14 20:33:22 by blume            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_fail(char *a, char *b)
{
	free(a);
	free(b);
	return (NULL);
}

static char	*ft_next(char *buffer)
{
	size_t	i;
	size_t	j;
	char	*rest;

	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
		return (ft_fail(buffer, NULL));
	rest = ft_calloc(ft_strlen(buffer) - i, sizeof(char));
	if (!rest)
		return (ft_fail(buffer, NULL));
	i++;
	j = 0;
	while (buffer[i])
		rest[j++] = buffer[i++];
	free(buffer);
	return (rest);
}

static char	*ft_line(char *buffer)
{
	char	*line;
	size_t	i;

	if (!buffer[0])
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = ft_calloc(i + 2, sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
	{
		line[i] = buffer[i];
		i++;
	}
	if (buffer[i] == '\n')
		line[i] = '\n';
	return (line);
}

static char	*read_file(int fd, char *res)
{
	char	*buf;
	ssize_t	n;

	buf = ft_calloc((size_t)BUFFER_SIZE + 1, sizeof(char));
	if (!buf)
		return (ft_fail(res, NULL));
	n = 1;
	while (n > 0 && !ft_strchr(res, '\n'))
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n < 0)
			return (ft_fail(res, buf));
		buf[n] = '\0';
		res = ft_join_free(res, buf);
		if (!res)
			return (ft_fail(NULL, buf));
	}
	free(buf);
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*buffer[BUFFER_MAX];
	char		*line;

	if (fd < 0 || fd >= BUFFER_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	if (!buffer[fd])
		buffer[fd] = ft_calloc(1, sizeof(char));
	if (!buffer[fd])
		return (NULL);
	buffer[fd] = read_file(fd, buffer[fd]);
	if (!buffer[fd])
		return (NULL);
	line = ft_line(buffer[fd]);
	if (!line)
	{
		free(buffer[fd]);
		buffer[fd] = NULL;
		return (NULL);
	}
	buffer[fd] = ft_next(buffer[fd]);
	return (line);
}

// #include <fcntl.h>
// #include <stdio.h>

// int	main(void)
// {
// 	int		fd;
// 	char	*line;

// 	fd = open("test.txt", O_RDONLY);
// 	if (fd < 0)
// 		return (1);
// 	line = get_next_line(fd);
// 	while (line)
// 	{
// 		printf("%s", line);
// 		free(line);
// 		line = get_next_line(fd);
// 	}
// 	close(fd);
// 	return (0);
// }
