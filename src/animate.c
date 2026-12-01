/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animate.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 18:39:39 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/18 18:02:42 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	animate_single(t_entity *entity)
{
	if (entity)
	{
		if (entity->anim == SA_SUMMON)
		{
			entity->anim_frame++;
			if (entity->anim_frame == FRAMES_PER_ANIMATION * 2)
				entity_set_anim(entity, SA_STAND);
		}
		else if (entity->anim == SA_EXIT)
		{
			if (entity->anim_frame < FRAMES_PER_ANIMATION * 2 - 1)
				entity->anim_frame++;
		}
		else if (entity->anim != SA_DIE)
			entity->anim_frame = (entity->anim_frame + 1)
				% FRAMES_PER_ANIMATION;
		else if (entity->anim_frame < FRAMES_PER_ANIMATION)
			entity->anim_frame++;
	}
	return ;
}

static void	animate_multiple(t_list *lst)
{
	while (lst)
	{
		animate_single(lst->content);
		lst = lst->next;
	}
	return ;
}

void	animate(t_game *game, long now)
{
	if (now - game->last_animation >= 1000000 / ANIMATIONS_PER_SEC)
	{
		game->last_animation = now;
		animate_single(game->player);
		animate_single(game->exit);
		animate_multiple(game->collectibles);
		animate_multiple(game->enemies);
	}
	return ;
}
