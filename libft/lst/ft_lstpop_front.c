/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstpop_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:35:26 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:35:27 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_lst.h"

t_list	*ft_lstpop_front(t_list **lst)
{
	t_list	*element;

	if (*lst == NULL)
		return (NULL);
	element = *lst;
	*lst = element->next;
	element->next = NULL;
	return (element);
}
