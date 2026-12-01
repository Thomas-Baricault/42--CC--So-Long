/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 15:53:50 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:08:12 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	map_count(t_map *map, char component)
{
	int			count;
	t_vector	pos;

	count = 0;
	pos.y = -1;
	while (++pos.y < map->size.y)
	{
		pos.x = -1;
		while (++pos.x < map->size.x)
			if (map_get(map, pos) == component)
				count++;
	}
	return (count);
}

static int	map_get_wall_anim(t_game *game, t_vector pos)
{
	return ((map_get(game->map, vec_add(pos, VEC_UP)) == '1')
		+ ((map_get(game->map, vec_add(pos, VEC_DOWN)) == '1') << 1)
		+ ((map_get(game->map, vec_add(pos, VEC_LEFT)) == '1') << 2)
		+ ((map_get(game->map, vec_add(pos, VEC_RIGHT)) == '1') << 3)
	);
}

char	map_get(t_map *map, t_vector pos)
{
	if (0 <= pos.x && pos.x < map->size.x && 0 <= pos.y
		&& pos.y < map->size.y)
		return (map->data[pos.y][pos.x]);
	return ('\0');
}

void	map_render(t_game *game)
{
	t_sprite	sprite;
	t_vector	i;

	sprite.scale = game->camera.zoom;
	i.y = -1;
	while (++i.y < game->map->size.y)
	{
		i.x = -1;
		while (++i.x < game->map->size.x)
		{
			sprite.pos = camera_transform(game, vec_mul(i, UNIT));
			if (map_get(game->map, i) == '1')
			{
				sprite.type = EL_WALL;
				sprite.anim = map_get_wall_anim(game, i);
			}
			else
			{
				sprite.type = EL_FLOOR;
				sprite.anim = 0;
			}
			render_sprite(game, sprite);
		}
	}
	return ;
}

void	map_set(t_map *map, t_vector pos, char component)
{
	if (0 <= pos.x && pos.x < map->size.x && 0 <= pos.y
		&& pos.y < map->size.y)
		map->data[pos.y][pos.x] = component;
	return ;
}
