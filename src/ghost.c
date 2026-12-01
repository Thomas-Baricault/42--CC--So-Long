/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ghost.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 12:20:27 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 13:36:08 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	ghost_simulate(t_game *game, t_entity *ghost)
{
	unsigned char	allowed;
	unsigned char	directions[8];
	int				i;
	int				j;

	if (ghost->pos.x % 16 == 0 && ghost->pos.y % 16 == 0)
	{
		allowed = (ghost->pos.y / UNIT > 1) * AC_MOVEUP
			+ (ghost->pos.y / UNIT < game->map->size.y - 2) * AC_MOVEDOWN
			+ (ghost->pos.x / UNIT > 1) * AC_MOVELEFT
			+ (ghost->pos.x / UNIT < game->map->size.x - 2) * AC_MOVERIGHT;
		if ((allowed & ghost->actions) == 0 || get_random() % 4 == 0)
		{
			i = -1;
			j = 0;
			while (++i <= 8)
				if (allowed & (1 << i))
					directions[j++] = (1 << i);
			ghost->actions = directions[get_random() % j];
		}
	}
	entity_move(game, ghost, 1, 1);
	return ;
}
