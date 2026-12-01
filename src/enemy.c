/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 17:54:29 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:51:54 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	enemy_destroy(t_game *game, t_entity *enemy)
{
	t_list	**ptr;

	ptr = &game->enemies;
	while (*ptr)
	{
		if ((*ptr)->content == enemy)
		{
			ft_lstdelone(ft_lstpop_at(ptr, 0), free);
			return ;
		}
		ptr = &(*ptr)->next;
	}
	return ;
}

int	enemy_simulate(t_game *game, t_entity *enemy)
{
	if (entity_is_dead(enemy))
		return (enemy_destroy(game, enemy), 1);
	if (entity_is_in_anim(enemy))
		return (0);
	if (entity_contact(enemy, game->player))
	{
		entity_set_anim(game->player, SA_DIE);
		return (0);
	}
	if (enemy->type == EL_GHOST)
		ghost_simulate(game, enemy);
	return (0);
}

char	*enemy_summon(t_game *game, int type, t_vector pos)
{
	t_entity	*enemy;
	t_list		*element;
	char		*error;

	error = entity_init(&enemy, type, vec_mul(pos, UNIT));
	if (error)
		return (error);
	element = ft_lstnew(enemy);
	if (element == NULL)
		return (entity_destroy(&enemy), "");
	ft_lstadd_back(&game->enemies, element);
	enemy->anim = SA_SUMMON;
	return (NULL);
}
