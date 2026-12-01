/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 12:19:16 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 13:37:40 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	camera_center(t_game *game, t_vector pos)
{
	t_vector	map_size;

	map_size = vec_mul(game->map->size, UNIT * game->camera.zoom);
	if (map_size.x <= WINDOW_WIDTH)
		game->camera.pos.x = (map_size.x - WINDOW_WIDTH) / 2;
	else
	{
		game->camera.pos.x = -WINDOW_WIDTH / 2 + pos.x * game->camera.zoom;
		if (game->camera.pos.x < -UNIT)
			game->camera.pos.x = -UNIT;
		else if (game->camera.pos.x > map_size.x - WINDOW_WIDTH + UNIT)
			game->camera.pos.x = map_size.x - WINDOW_WIDTH + UNIT;
	}
	if (map_size.y <= WINDOW_HEIGHT)
		game->camera.pos.y = (map_size.y - WINDOW_HEIGHT) / 2;
	else
	{
		game->camera.pos.y = -WINDOW_HEIGHT / 2 + pos.y * game->camera.zoom;
		if (game->camera.pos.y < -UNIT)
			game->camera.pos.y = -UNIT;
		else if (game->camera.pos.y > map_size.y - WINDOW_HEIGHT + UNIT)
			game->camera.pos.y = map_size.y - WINDOW_HEIGHT + UNIT;
	}
	game->camera.pos = vec_div(game->camera.pos, game->camera.zoom);
	return ;
}

void	camera_setup(t_game *game)
{
	t_vector	cell;

	cell.x = WINDOW_WIDTH / game->map->size.x;
	cell.y = WINDOW_HEIGHT / game->map->size.y;
	if (cell.y < cell.x)
		cell.x = cell.y;
	game->camera.zoom = cell.x / UNIT;
	if (game->camera.zoom < MIN_ZOOM)
		game->camera.zoom = MIN_ZOOM;
	camera_center(game, vec_div(vec_mul(game->map->size, UNIT), 2));
	return ;
}

void	camera_simulate(t_game *game)
{
	if (game->player)
		camera_center(game, game->player->pos);
	return ;
}

t_vector	camera_transform(t_game *game, t_vector pos)
{
	return (vec_mul(vec_sub(pos, game->camera.pos), game->camera.zoom));
}
