/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 02:18:03 by tbaricau          #+#    #+#             */
/*   Updated: 2025/10/18 17:46:26 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_str.h"

char	*ft_strtrim(const char *s1, const char *set)
{
	size_t	beg;
	size_t	end;

	beg = 0;
	end = ft_strlen(s1) - 1;
	while (s1[beg] && ft_strchr(set, s1[beg]))
		beg++;
	while (end >= beg && ft_strchr(set, s1[end]))
		end--;
	return (ft_substr(s1, beg, end - beg + 1));
}
