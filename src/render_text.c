/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_text.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 16:06:27 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/18 18:25:42 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

t_vector	render_nbr(t_game *game, t_vector pos, int scale, unsigned int nbr)
{
	char	s[2];

	if (nbr > 9)
		pos = render_nbr(game, pos, scale, nbr / 10);
	s[0] = nbr % 10 + '0';
	s[1] = '\0';
	render_str(game, pos, scale, s);
	return (vec_add(pos, vec_mul(VEC_RIGHT, UNIT * scale)));
}

void	render_str(t_game *game, t_vector pos, int scale, const char *s)
{
	t_sprite	sprite;

	sprite.pos = pos;
	sprite.type = EL_CHARS;
	sprite.scale = scale;
	while (*s)
	{
		sprite.anim = -1;
		if (ft_isalpha(*s))
			sprite.anim = ft_toupper(*s) - 'A';
		else if (ft_isdigit(*s))
			sprite.anim = *s - '0' + 26;
		else if (*s != ' ')
			sprite.pos.x -= UNIT * scale;
		if (sprite.anim >= 0)
			render_sprite(game, sprite);
		sprite.pos.x += UNIT * scale;
		s++;
	}
	return ;
}

void	render_str_center(t_game *game, t_vector pos, int scale, const char *s)
{
	render_str(game, vec_sub(pos, vec_div(vec_mul((t_vector){ft_strlen(s), 1},
					UNIT * scale), 2)), scale, s);
	return ;
}
