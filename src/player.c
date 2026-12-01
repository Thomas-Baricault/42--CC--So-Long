/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 12:38:41 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:51:35 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	player_simulate(t_game *game)
{
	if (game->player == NULL)
		return ;
	if (entity_is_dead(game->player))
		return (entity_destroy(&game->player), game_set_state(game, GS_LOSE));
	if (game->player->anim == SA_EXIT
		&& game->player->anim_frame == FRAMES_PER_ANIMATION * 2 - 1)
		return (entity_destroy(&game->player), game_set_state(game, GS_WIN));
	if (entity_is_in_anim(game->player))
		return ;
	if (entity_contact(game->player, game->exit))
	{
		game->player->pos = game->exit->pos;
		entity_set_anim(game->player, SA_EXIT);
		return ;
	}
	game->move_count += entity_move(game, game->player, PLAYER_SPEED, 0);
	return ;
}

char	*player_summon(t_game *game, t_vector pos)
{
	char	*error;

	error = entity_init(&game->player, EL_PLAYER, vec_mul(pos, UNIT));
	if (error)
		return (error);
	game->player->anim = SA_SUMMON;
	return (NULL);
}
