/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 14:34:14 by tbaricau          #+#    #+#             */
/*   Updated: 2025/10/21 12:54:21 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_str.h"

char	*ft_strdup(const char *s)
{
	size_t	length;
	char	*ptr;

	length = ft_strlen(s) + 1;
	ptr = (char *)ft_calloc(length, sizeof(char));
	if (ptr == NULL)
		return (NULL);
	ft_memcpy(ptr, s, length);
	return (ptr);
}
