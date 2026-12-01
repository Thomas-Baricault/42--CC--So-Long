/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   collectible.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 12:32:46 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:34:07 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	collectible_destroy(t_game *game, t_entity *collectible)
{
	t_list	**ptr;

	ptr = &game->collectibles;
	while (*ptr)
	{
		if ((*ptr)->content == collectible)
		{
			map_set(game->map, vec_div(collectible->pos, UNIT), '0');
			ft_lstdelone(ft_lstpop_at(ptr, 0), free);
			return ;
		}
		ptr = &(*ptr)->next;
	}
	return ;
}

int	collectible_simulate(t_game *game, t_entity *collectible)
{
	char	*error;

	if (entity_is_dead(collectible))
	{
		collectible_destroy(game, collectible);
		if (game->collectibles == NULL)
		{
			error = exit_summon(game);
			if (error)
				return (game_destroy(&game), exit_error("entity", error), 0);
		}
		return (1);
	}
	if (entity_contact(game->player, collectible))
		entity_set_anim(collectible, SA_DIE);
	return (0);
}

char	*collectible_summon(t_game *game, t_vector pos)
{
	t_entity	*collectible;
	t_list		*element;
	char		*error;

	error = entity_init(&collectible, EL_COLLECTIBLE, vec_mul(pos, UNIT));
	if (error)
		return (error);
	element = ft_lstnew(collectible);
	if (element == NULL)
		return (entity_destroy(&collectible), "");
	ft_lstadd_back(&game->collectibles, element);
	collectible->anim = SA_SUMMON;
	return (NULL);
}
