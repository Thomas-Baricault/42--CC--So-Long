/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_move.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 20:38:35 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:50:05 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	check_wall(t_game *game, t_vector pos, int dx, int dy)
{
	return (map_get(game->map, vec_add(vec_div(pos, UNIT),
				(t_vector){dx, dy})) == '1');
}

int	entity_move_down(t_game *game, t_entity *entity, int speed, int ghost)
{
	t_vector	pos;
	int			remain;

	pos = vec_add(entity->pos, (t_vector){0, UNIT - 1});
	remain = UNIT - pos.y % UNIT - 1;
	if (!ghost && remain < speed && (check_wall(game, pos, 0, 1)
			|| (pos.x % UNIT > 0 && check_wall(game, pos, 1, 1))))
		speed = remain;
	entity->pos.y += speed;
	return (speed > 0);
}

int	entity_move_left(t_game *game, t_entity *entity, int speed, int ghost)
{
	t_vector	pos;
	int			remain;

	pos = entity->pos;
	remain = pos.x % UNIT;
	if (!ghost && remain < speed && (check_wall(game, pos, -1, 0)
			|| (pos.y % UNIT > 0 && check_wall(game, pos, -1, 1))))
		speed = remain;
	entity->pos.x -= speed;
	return (speed > 0);
}

int	entity_move_right(t_game *game, t_entity *entity, int speed, int ghost)
{
	t_vector	pos;
	int			remain;

	pos = vec_add(entity->pos, (t_vector){UNIT - 1, 0});
	remain = UNIT - pos.x % UNIT - 1;
	if (!ghost && remain < speed && (check_wall(game, pos, 1, 0)
			|| (pos.y % UNIT > 0 && check_wall(game, pos, 1, 1))))
		speed = remain;
	entity->pos.x += speed;
	return (speed > 0);
}

int	entity_move_up(t_game *game, t_entity *entity, int speed, int ghost)
{
	t_vector	pos;
	int			remain;

	pos = entity->pos;
	remain = pos.y % UNIT;
	if (!ghost && remain < speed && (check_wall(game, pos, 0, -1)
			|| (pos.x % UNIT > 0 && check_wall(game, pos, 1, -1))))
		speed = remain;
	entity->pos.y -= speed;
	return (speed > 0);
}
