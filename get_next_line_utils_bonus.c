/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blume <blume@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:47:21 by blume             #+#    #+#             */
/*   Updated: 2026/12/15 19:20:54 by blume            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

size_t	ft_chunk(const char *buf)
{
	size_t	n;

	n = 0;
	while (buf[n] && buf[n] != '\n')
		n++;
	if (buf[n] == '\n')
		n++;
	return (n);
}

void	ft_copy(char *dst, const char *src, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		dst[i] = src[i];
		i++;
	}
}

char	*ft_append(char *line, const char *buf)
{
	size_t	len;
	size_t	n;
	char	*res;

	len = 0;
	if (line)
		len = ft_strlen(line);
	n = ft_chunk(buf);
	res = malloc(len + n + 1);
	if (!res)
	{
		free(line);
		return (NULL);
	}
	ft_copy(res, line, len);
	ft_copy(res + len, buf, n);
	res[len + n] = '\0';
	free(line);
	return (res);
}
