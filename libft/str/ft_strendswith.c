/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strendswith.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 14:10:13 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/15 14:13:50 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_str.h"

int	ft_strendswith(const char *s, const char *end)
{
	size_t	s_len;
	size_t	end_len;

	s_len = ft_strlen(s);
	end_len = ft_strlen(end);
	if (end_len > s_len)
		return (0);
	return (ft_strncmp(s + s_len - end_len, end, end_len) == 0);
}
