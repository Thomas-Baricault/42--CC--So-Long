/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 15:59:39 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:43:16 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	game_zero(t_game *game)
{
	int	i;

	game->mlx_ptr = NULL;
	game->win_ptr = NULL;
	game->buffer = NULL;
	game->map = NULL;
	i = 0;
	while (i < EL_N)
		game->spritesheets[i++] = NULL;
	game->player = NULL;
	game->exit = NULL;
	game->collectibles = NULL;
	game->enemies = NULL;
	game->last_frame = 0;
	game->last_animation = 0;
	game->last_simulation = 0;
	game->last_count_down = 0;
	game->last_spawn = 0;
	game->count_down = 0;
	game->move_count = 0;
	game->state = 0;
	return ;
}

void	game_destroy(t_game **game)
{
	int	i;

	if (*game)
	{
		if ((*game)->buffer)
			img_destroy(&(*game)->buffer);
		map_destroy(&(*game)->map);
		i = 0;
		while (i < EL_N)
			img_destroy(&(*game)->spritesheets[i++]);
		entity_destroy(&(*game)->player);
		entity_destroy(&(*game)->exit);
		ft_lstclear(&(*game)->collectibles, free);
		ft_lstclear(&(*game)->enemies, free);
		if ((*game)->win_ptr)
			mlx_destroy_window((*game)->mlx_ptr, (*game)->win_ptr);
		if ((*game)->mlx_ptr)
		{
			mlx_destroy_display((*game)->mlx_ptr);
			free((*game)->mlx_ptr);
		}
		free(*game);
		*game = NULL;
	}
	return ;
}

void	game_init(t_game **game, char *path)
{
	char	*error;

	*game = malloc(sizeof(t_game));
	if (*game == NULL)
		return (exit_error("game", NULL));
	game_zero(*game);
	(*game)->mlx_ptr = mlx_init();
	if ((*game)->mlx_ptr == NULL)
		return (game_destroy(game), exit_error("mlx", "Failed to init mlx"));
	error = img_init_empty(*game, &(*game)->buffer, WINDOW_WIDTH,
			WINDOW_HEIGHT);
	if (error)
		return (game_destroy(game), exit_error("buffer", error));
	game_load(game, path);
	(*game)->win_ptr = mlx_new_window((*game)->mlx_ptr, WINDOW_WIDTH,
			WINDOW_HEIGHT, "So Long");
	if ((*game)->win_ptr == NULL)
		return (game_destroy(game), exit_error("window", "Creation failed"));
	camera_setup(*game);
	(*game)->state = GS_BEGIN;
	(*game)->count_down = 3;
	return ;
}
