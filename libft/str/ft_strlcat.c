/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 16:26:51 by tbaricau          #+#    #+#             */
/*   Updated: 2025/10/17 02:34:33 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_str.h"

size_t	ft_strlcat(char *dest, const char *src, size_t size)
{
	size_t	len_dest;
	size_t	len_src;
	size_t	i;

	len_dest = ft_strlen(dest);
	len_src = ft_strlen(src);
	if (size == 0)
		return (len_src);
	if (len_src == 0)
	{
		if (len_dest < size)
			return (len_dest);
		return (size);
	}
	i = len_dest;
	while (i < size - 1 && *src)
		dest[i++] = *src++;
	dest[i++] = '\0';
	if (len_dest > size)
		return (len_src + size);
	return (len_dest + len_src);
}
