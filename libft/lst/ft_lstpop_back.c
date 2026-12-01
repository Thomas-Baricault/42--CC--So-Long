/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstpop_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:35:28 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:35:29 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_lst.h"

t_list	*ft_lstpop_back(t_list **lst)
{
	t_list	*element;

	if (*lst == NULL)
		return (NULL);
	while ((*lst)->next)
		lst = &(*lst)->next;
	element = *lst;
	*lst = element->next;
	element->next = NULL;
	return (element);
}
