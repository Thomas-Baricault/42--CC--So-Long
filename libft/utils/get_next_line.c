/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/24 09:07:33 by tbaricau          #+#    #+#             */
/*   Updated: 2025/10/24 13:01:02 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_utils.h"

static size_t	ft_strpush(char **s0, char *s1, size_t len)
{
	char	*res;
	size_t	i;
	size_t	j;

	if (*s0)
		res = (char *)malloc(sizeof(char) * (ft_strlen(*s0) + len + 1));
	else
		res = (char *)malloc(sizeof(char) * (len + 1));
	if (res == NULL)
	{
		free(*s0);
		*s0 = res;
		return (0);
	}
	i = 0;
	j = 0;
	while (*s0 && (*s0)[j])
		res[i++] = (*s0)[j++];
	j = 0;
	while (j < len)
		res[i++] = s1[j++];
	res[i] = '\0';
	free(*s0);
	*s0 = res;
	return (len);
}

static void	ft_strlshift(char *s, size_t offset)
{
	size_t	i;

	i = 0;
	while (s[offset])
		s[i++] = s[offset++];
	s[i] = '\0';
	return ;
}

static char	*ft_freeonerror(char *s, ssize_t error)
{
	if (error == 0)
		return (s);
	free(s);
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	buffer[GNL_BUFFER_SIZE + 1];
	char		*res;
	size_t		pos;
	ssize_t		size;

	res = NULL;
	while (1)
	{
		pos = 0;
		while (buffer[pos] && !(pos && buffer[pos - 1] == '\n'))
			pos++;
		if (pos)
			ft_strlshift(buffer, ft_strpush(&res, buffer, pos));
		if (pos && (res == NULL || (res && res[ft_strlen(res) - 1] == '\n')))
			return (res);
		size = read(fd, buffer, GNL_BUFFER_SIZE);
		if (size <= 0)
			return (ft_freeonerror(res, size));
		buffer[size] = '\0';
	}
	return (NULL);
}
