/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   entity.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 19:20:38 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:36:24 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	entity_zero(t_entity *entity)
{
	entity->type = 0;
	entity->pos = VEC_ZERO;
	entity->actions = 0;
	entity->anim = 0;
	entity->anim_frame = 0;
	return ;
}

void	entity_destroy(t_entity **entity)
{
	if (*entity)
	{
		free(*entity);
		*entity = NULL;
	}
	return ;
}

char	*entity_init(t_entity **entity, int type, t_vector pos)
{
	*entity = malloc(sizeof(t_entity));
	if (*entity == NULL)
		return ("");
	entity_zero(*entity);
	(*entity)->type = type;
	(*entity)->pos = pos;
	return (NULL);
}
