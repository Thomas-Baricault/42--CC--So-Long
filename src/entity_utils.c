/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:47:47 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:51:28 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	entity_contact(t_entity *a, t_entity *b)
{
	return (a && b && !(a->pos.x >= b->pos.x + UNIT
			|| b->pos.x >= a->pos.x + UNIT
			|| a->pos.y >= b->pos.y + UNIT
			|| b->pos.y >= a->pos.y + UNIT));
}

int	entity_is_dead(t_entity *entity)
{
	return (entity->anim == SA_DIE
		&& entity->anim_frame == FRAMES_PER_ANIMATION);
}

int	entity_is_in_anim(t_entity *entity)
{
	return (entity->anim == SA_SUMMON
		|| entity->anim == SA_DIE
		|| entity->anim == SA_EXIT);
}

int	entity_move(t_game *game, t_entity *entity, int speed, int ghost)
{
	int	move_count;

	move_count = 0;
	entity->anim = SA_STAND;
	if ((entity->actions & AC_MOVEUP) && !(entity->actions & AC_MOVEDOWN)
		&& entity_move_up(game, entity, speed, ghost) && ++move_count)
		entity->anim = SA_MOVEUP;
	if ((entity->actions & AC_MOVEDOWN) && !(entity->actions & AC_MOVEUP)
		&& entity_move_down(game, entity, speed, ghost) && ++move_count)
		entity->anim = SA_MOVEDOWN;
	if ((entity->actions & AC_MOVELEFT) && !(entity->actions & AC_MOVERIGHT)
		&& entity_move_left(game, entity, speed, ghost) && ++move_count)
		entity->anim = SA_MOVELEFT;
	if ((entity->actions & AC_MOVERIGHT) && !(entity->actions & AC_MOVELEFT)
		&& entity_move_right(game, entity, speed, ghost) && ++move_count)
		entity->anim = SA_MOVERIGHT;
	return (move_count);
}

void	entity_set_anim(t_entity *entity, int anim)
{
	if (anim != entity->anim)
	{
		entity->anim = anim;
		entity->anim_frame = 0;
	}
	return ;
}
