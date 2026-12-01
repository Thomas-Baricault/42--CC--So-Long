/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 01:13:02 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/15 12:22:58 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_utils.h"

static size_t	ft_count_word(const char *s, char c)
{
	size_t		count;
	const char	*ptr;

	count = 0;
	while (*s)
	{
		ptr = s;
		while (*ptr && *ptr != c)
			ptr++;
		if (ptr != s)
			count++;
		s = ptr;
		if (*s)
			s++;
	}
	return (count);
}

char	**ft_split(const char *s, char c)
{
	char		**res;
	const char	*ptr;
	size_t		i;

	res = ft_calloc(ft_count_word(s, c) + 1, sizeof(char *));
	if (res == NULL)
		return (NULL);
	i = 0;
	while (*s)
	{
		ptr = s;
		while (*ptr && *ptr != c)
			ptr++;
		if (ptr != s)
		{
			res[i++] = ft_substr(s, 0, ptr - s);
			if (res[i - 1] == NULL)
				return (ft_tabclear(&res), NULL);
		}
		s = ptr;
		if (*s)
			s++;
	}
	res[i] = NULL;
	return (res);
}
