/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 18:26:21 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:07:24 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	*game_load_sprites(t_game *game)
{
	char	*names[EL_N];
	char	*error;
	int		i;

	names[EL_CHARS] = "chars";
	names[EL_FLOOR] = "floor";
	names[EL_WALL] = "wall";
	names[EL_EXIT] = "exit";
	names[EL_COLLECTIBLE] = "collectible";
	names[EL_PLAYER] = "player";
	names[EL_GHOST] = "ghost";
	i = -1;
	while (++i < EL_N)
	{
		error = img_init_from_file(game, &game->spritesheets[i], names[i]);
		if (error)
			return (error);
	}
	return (NULL);
}

static char	*game_init_entities(t_game *game)
{
	t_vector	i;
	char		*error;

	error = NULL;
	i.y = -1;
	while (++i.y < game->map->size.y)
	{
		i.x = -1;
		while (++i.x < game->map->size.x)
		{
			if (map_get(game->map, i) == 'C')
				error = collectible_summon(game, i);
			else if (map_get(game->map, i) == 'P')
			{
				error = player_summon(game, i);
				map_set(game->map, i, '0');
			}
			if (error)
				return (error);
		}
	}
	return (NULL);
}

void	game_load(t_game **game, char *path)
{
	char	*error;

	error = map_init(&(*game)->map, path);
	if (error)
		return (game_destroy(game), exit_error("map", error));
	error = game_init_entities(*game);
	if (error)
		return (game_destroy(game), exit_error("entity", error));
	error = game_load_sprites(*game);
	if (error)
		return (game_destroy(game), exit_error("texture", error));
}

void	game_set_state(t_game *game, int state)
{
	game->state = state;
	return ;
}
