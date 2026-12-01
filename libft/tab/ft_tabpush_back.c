/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tabpush_back.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 12:12:52 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/15 12:26:11 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_tab.h"

void	ft_tabpush_back(char ***tab, char *s)
{
	char	**res;
	size_t	size;

	size = ft_tabsize(*tab);
	res = ft_calloc(size + 2, sizeof(char *));
	if (res == NULL)
		return (ft_tabclear(tab));
	res[size + 1] = NULL;
	res[size] = s;
	while (size-- > 0)
		res[size] = (*tab)[size];
	free(*tab);
	*tab = res;
	return ;
}
