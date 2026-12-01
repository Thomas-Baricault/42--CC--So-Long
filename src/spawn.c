/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   spawn.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 11:51:52 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 13:35:25 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	spawn(t_game *game, long now)
{
	t_vector	pos;
	char		*error;

	if (now - game->last_spawn >= 1000000 * SPAWN_INTERVAL)
	{
		game->last_spawn = now;
		if (map_count(game->map, '0')
			&& ft_lstsize(game->enemies) < MAX_N_ENEMIES)
		{
			pos = VEC_ZERO;
			while (map_get(game->map, pos) != '0')
				pos = (t_vector){get_random() % game->map->size.x,
					get_random() % game->map->size.y};
			error = enemy_summon(game, EL_GHOST, pos);
			if (error)
				return (game_destroy(&game), exit_error("entity", error));
		}
	}
	return ;
}
