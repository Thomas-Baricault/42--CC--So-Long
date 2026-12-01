/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstindex_of.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:35:34 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:35:35 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_lst.h"

size_t	ft_lstindex_of(t_list *lst, t_list *search)
{
	size_t	i;

	if (lst == NULL)
		return ((size_t)(-1));
	if (lst == search)
		return (0);
	i = ft_lstindex_of(lst->next, search);
	if (i == (size_t)-1)
		return ((size_t)(-1));
	return (i + 1);
}
