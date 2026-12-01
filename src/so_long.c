/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:46:35 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/16 21:19:17 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	main(int argc, char **argv)
{
	t_game	*game;

	if (argc != 2)
		usage_error();
	game_init(&game, argv[1]);
	mlx_hook(game->win_ptr, 17, 0, close_hook, game);
	mlx_hook(game->win_ptr, 2, 1, key_press_hook, game);
	mlx_hook(game->win_ptr, 3, 2, key_release_hook, game);
	mlx_mouse_hook(game->win_ptr, mouse_hook, game);
	mlx_loop_hook(game->mlx_ptr, loop_hook, game);
	mlx_loop(game->mlx_ptr);
	game_destroy(&game);
	return (0);
}
