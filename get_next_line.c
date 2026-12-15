/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blume <blume@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:47:01 by blume             #+#    #+#             */
/*   Updated: 2026/12/15 19:23:06 by blume            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static ssize_t	ft_fill(int fd, char *buf)
{
	ssize_t	n;

	if (buf[0])
		return (1);
	n = read(fd, buf, BUFFER_SIZE);
	if (n < 0)
		buf[0] = '\0';
	else
		buf[n] = '\0';
	return (n);
}

static int	ft_shift(char *buf)
{
	size_t	i;
	size_t	j;
	int		nl;

	i = 0;
	while (buf[i] && buf[i] != '\n')
		i++;
	nl = (buf[i] == '\n');
	i += nl;
	j = 0;
	while (buf[i])
		buf[j++] = buf[i++];
	buf[j] = '\0';
	return (nl);
}

char	*get_next_line(int fd)
{
	static char	buf[BUFFER_SIZE + 1];
	char		*line;
	ssize_t		n;

	if (fd < 0 || BUFFER_SIZE < 0)
		return (NULL);
	line = NULL;
	n = ft_fill(fd, buf);
	while (n > 0)
	{
		line = ft_append(line, buf);
		if (!line)
			return (NULL);
		if (ft_shift(buf))
			return (line);
		n = ft_fill(fd, buf);
	}
	if (n < 0)
	{
		free(line);
		return (NULL);
	}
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
