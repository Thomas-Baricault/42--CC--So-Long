/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 15:58:44 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/18 16:05:58 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	render_clear(t_game *game)
{
	ft_bzero(game->buffer->data, game->buffer->size.x * game->buffer->size.y
		* 4);
	return ;
}

void	render_pixel(t_game *game, t_vector pos, int scale, int color)
{
	t_vector	i;

	if ((color & 0xff000000) == 0)
	{
		i.y = -1;
		while (++i.y < scale)
		{
			i.x = -1;
			while (++i.x < scale)
				img_set(game->buffer, vec_add(pos, i), color);
		}
	}
	return ;
}

void	render_sprite(t_game *game, t_sprite sprite)
{
	t_image		*sheet;
	t_vector	origin;
	t_vector	i;

	sheet = game->spritesheets[sprite.type];
	origin.x = (sprite.anim % (sheet->size.x / UNIT)) * UNIT;
	origin.y = (sprite.anim / (sheet->size.x / UNIT)) * UNIT;
	i.y = -1;
	while (++i.y < UNIT)
	{
		i.x = -1;
		while (++i.x < UNIT)
			render_pixel(game, vec_add(sprite.pos, vec_mul(i, sprite.scale)),
				sprite.scale, img_get(sheet, vec_add(origin, i)));
	}
	return ;
}

void	render_update(t_game *game)
{
	mlx_put_image_to_window(game->mlx_ptr, game->win_ptr,
		game->buffer->img_ptr, 0, 0);
	return ;
}
