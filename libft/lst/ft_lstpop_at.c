/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstpop_at.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:35:29 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:35:31 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_lst.h"

t_list	*ft_lstpop_at(t_list **lst, size_t i)
{
	if (*lst == NULL)
		return (NULL);
	if (i == 0)
		return (ft_lstpop_front(lst));
	return (ft_lstpop_at(&(*lst)->next, i - 1));
}
