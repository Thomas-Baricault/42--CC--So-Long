/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstat.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:35:35 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/14 18:35:37 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft_lst.h"

t_list	*ft_lstat(t_list *lst, size_t i)
{
	if (lst == NULL)
		return (NULL);
	if (i == 0)
		return (lst);
	return (ft_lstat(lst->next, i - 1));
}
