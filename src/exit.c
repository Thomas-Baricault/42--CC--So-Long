/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 18:17:16 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/17 23:25:14 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

char	*exit_summon(t_game *game)
{
	char	*error;

	error = entity_init(&game->exit, EL_EXIT, vec_mul(game->map->exit, UNIT));
	if (error)
		return (error);
	game->exit->anim = SA_SUMMON;
	return (NULL);
}
