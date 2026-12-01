/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 14:19:39 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:48:04 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	close_hook(t_game *game)
{
	mlx_loop_end(game->mlx_ptr);
	return (0);
}

int	key_press_hook(int code, t_game *game)
{
	if (code == 65307)
		return (close_hook(game));
	if (game->player)
	{
		if (code == K_MOVEUP)
			game->player->actions |= AC_MOVEUP;
		else if (code == K_MOVEDOWN)
			game->player->actions |= AC_MOVEDOWN;
		else if (code == K_MOVELEFT)
			game->player->actions |= AC_MOVELEFT;
		else if (code == K_MOVERIGHT)
			game->player->actions |= AC_MOVERIGHT;
	}
	return (0);
}

int	key_release_hook(int code, t_game *game)
{
	if (game->player)
	{
		if (code == K_MOVEUP)
			game->player->actions -= (game->player->actions & AC_MOVEUP);
		else if (code == K_MOVEDOWN)
			game->player->actions -= (game->player->actions & AC_MOVEDOWN);
		else if (code == K_MOVELEFT)
			game->player->actions -= (game->player->actions & AC_MOVELEFT);
		else if (code == K_MOVERIGHT)
			game->player->actions -= (game->player->actions & AC_MOVERIGHT);
	}
	return (0);
}

int	loop_hook(t_game *game)
{
	long	now;

	now = get_time();
	if (game->state == GS_BEGIN && now - game->last_count_down >= 1000000)
	{
		game->last_count_down = now;
		if (game->count_down == 0)
			game->state = GS_PLAY;
		game->count_down--;
	}
	else if (game->state == GS_PLAY)
	{
		spawn(game, now);
		simulate(game, now);
	}
	if (game->state != GS_BEGIN)
		animate(game, now);
	render(game, now);
	return (0);
}

int	mouse_hook(int button, int x, int y, t_game *game)
{
	(void)game;
	printf("%d %d %d\n", button, x, y);
	return (0);
}
