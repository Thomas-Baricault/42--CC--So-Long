/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tabdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 13:33:00 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/15 16:24:33 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_tab.h"

char	**ft_tabdup(char **tab)
{
	size_t	size;
	char	**res;

	size = ft_tabsize(tab) + 1;
	res = ft_calloc(size, sizeof(char *));
	if (res == NULL)
		return (NULL);
	res[--size] = NULL;
	while (size-- > 0)
	{
		res[size] = ft_strdup(tab[size]);
		if (res[size] == NULL)
			return (ft_tabclear(&res), NULL);
	}
	return (res);
}
