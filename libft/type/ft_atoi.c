/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 14:42:27 by tbaricau          #+#    #+#             */
/*   Updated: 2025/10/18 16:21:11 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_type.h"

int	ft_atoi(const char *nptr)
{
	long	i;
	int		sign;

	i = 0;
	sign = 1;
	while (*nptr && ft_isspace(*nptr))
		nptr++;
	if (*nptr == '-' || *nptr == '+')
		sign = (*nptr++ == '+') * 2 - 1;
	while (*nptr && ft_isdigit(*nptr))
	{
		if (__LONG_MAX__ - i * 10 < *nptr - '0')
			return ((-sign - 1) / 2);
		i = i * 10 - '0' + *nptr++;
	}
	return (sign * i);
}
