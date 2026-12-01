/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 15:18:39 by tbaricau          #+#    #+#             */
/*   Updated: 2025/10/17 15:31:39 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_lst.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*ptr;
	void	*content;

	if (lst == NULL)
		return (NULL);
	content = f(lst->content);
	ptr = ft_lstnew(content);
	if (ptr)
		ptr->next = ft_lstmap(lst->next, f, del);
	else
		del(content);
	return (ptr);
}
