/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   img_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 18:23:44 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/16 18:43:20 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	img_get(t_image *img, t_vector pos)
{
	return (*(int *)(img->data + img->line_size * pos.y + 4 * pos.x));
}

void	img_set(t_image *img, t_vector pos, int color)
{
	if (0 <= pos.x && pos.x < img->size.x && 0 <= pos.y && pos.y < img->size.y)
		*(int *)(img->data + img->line_size * pos.y + 4 * pos.x) = color;
	return ;
}
