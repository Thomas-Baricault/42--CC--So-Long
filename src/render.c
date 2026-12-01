/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 18:43:44 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:40:26 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	render_single(t_game *game, t_entity *entity)
{
	t_sprite	sprite;

	if (entity)
	{
		sprite.pos = camera_transform(game, entity->pos);
		sprite.type = entity->type;
		sprite.anim = entity->anim * FRAMES_PER_ANIMATION + entity->anim_frame;
		sprite.scale = game->camera.zoom;
		render_sprite(game, sprite);
	}
	return ;
}

static void	render_multiple(t_game *game, t_list *lst)
{
	while (lst)
	{
		render_single(game, lst->content);
		lst = lst->next;
	}
	return ;
}

void	render(t_game *game, long now)
{
	if (now - game->last_frame >= 1000000 / FRAMES_PER_SEC)
	{
		game->last_frame = now;
		render_clear(game);
		map_render(game);
		camera_simulate(game);
		render_single(game, game->exit);
		render_single(game, game->player);
		render_multiple(game, game->collectibles);
		render_multiple(game, game->enemies);
		render_nbr(game, (t_vector){8, 8}, UI_SCALE, game->move_count);
		if (game->state == GS_BEGIN)
			render_nbr(game, vec_sub(vec_div(VEC_WIN, 2),
					vec_mul(VEC_ONES, UNIT)), UI_SCALE * 2, game->count_down);
		else if (game->state == GS_WIN)
			render_str_center(game, vec_div(VEC_WIN, 2), UI_SCALE * 2,
				"YOU WIN");
		else if (game->state == GS_LOSE)
			render_str_center(game, vec_div(VEC_WIN, 2), UI_SCALE * 2,
				"YOU LOSE");
		render_update(game);
	}
	return ;
}
