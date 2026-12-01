/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tabclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:35:02 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/15 16:10:48 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_tab.h"

void	ft_tabclear(char ***tab)
{
	char	**ptr;

	if (*tab == NULL)
		return ;
	ptr = *tab;
	while (*ptr)
		free(*ptr++);
	free(*tab);
	*tab = NULL;
	return ;
}
