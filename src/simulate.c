/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 18:49:48 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:47:57 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	simulate_multiple(t_game *game, t_list **lst,
	int (*f)(t_game *, t_entity *))
{
	while (*lst)
		if (!f(game, (*lst)->content))
			lst = &(*lst)->next;
	return ;
}

void	simulate(t_game *game, long now)
{
	if (now - game->last_simulation >= 1000000 / SIMULATIONS_PER_SEC)
	{
		game->last_simulation = now;
		player_simulate(game);
		simulate_multiple(game, &game->collectibles, collectible_simulate);
		simulate_multiple(game, &game->enemies, enemy_simulate);
	}
	return ;
}
