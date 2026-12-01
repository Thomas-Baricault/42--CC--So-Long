/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 15:17:12 by tbaricau          #+#    #+#             */
/*   Updated: 2025/10/21 11:44:37 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_str.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	int	diff;

	while (*s1 || *s2)
	{
		diff = (unsigned char)*s1++ - (unsigned char)*s2++;
		if (diff)
			return (diff);
	}
	return (0);
}
