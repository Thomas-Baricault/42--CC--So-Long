/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 01:37:25 by tbaricau          #+#    #+#             */
/*   Updated: 2025/10/15 03:40:30 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_type.h"

static size_t	ft_intlen(int n)
{
	size_t	len;

	if (n == 0)
		return (1);
	len = 0;
	while (n && ++len)
		n /= 10;
	return (len);
}

char	*ft_itoa(int n)
{
	char	*res;
	long	nl;
	int		neg;
	size_t	i;

	nl = n;
	neg = (nl < 0);
	if (nl < 0)
		nl = -nl;
	i = ft_intlen(nl);
	res = ft_calloc(neg + i + 1, sizeof(char));
	if (res == NULL)
		return (NULL);
	res[neg + i] = '\0';
	if (neg)
		res[0] = '-';
	while (i--)
	{
		res[neg + i] = '0' + nl % 10;
		nl /= 10;
	}
	return (res);
}
