/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 13:23:31 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:08:04 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static t_vector	map_get_pos(t_map *map, char component)
{
	t_vector	pos;

	pos.y = -1;
	while (++pos.y < map->size.y)
	{
		pos.x = -1;
		while (++pos.x < map->size.x)
			if (map_get(map, pos) == component)
				return (pos);
	}
	pos.x = -1;
	pos.y = -1;
	return (pos);
}

static void	map_fill(t_map *map, int x, int y)
{
	map->data[y][x] = '1';
	if (map->data[y - 1][x] != '1')
		map_fill(map, x, y - 1);
	if (map->data[y + 1][x] != '1')
		map_fill(map, x, y + 1);
	if (map->data[y][x - 1] != '1')
		map_fill(map, x - 1, y);
	if (map->data[y][x + 1] != '1')
		map_fill(map, x + 1, y);
	return ;
}

static char	*map_check_shape(t_map *map)
{
	int	i;

	map->size.x = -1;
	map->size.y = 0;
	while (map->data && map->data[map->size.y])
	{
		if (map->size.x == -1)
			map->size.x = ft_strlen(map->data[map->size.y]);
		else if ((int)ft_strlen(map->data[map->size.y]) != map->size.x)
			return ("The map is not rectangular");
		map->size.y++;
	}
	if (map->size.x <= 0)
		return ("The map is empty");
	i = -1;
	while (++i < map->size.x)
		if (map->data[0][i] != '1' || map->data[map->size.y - 1][i] != '1')
			return ("The map is not surrounded by walls");
	i = -1;
	while (++i < map->size.y)
		if (map->data[i][0] != '1' || map->data[i][map->size.x - 1] != '1')
			return ("The map is not surrounded by walls");
	return (NULL);
}

char	*map_check(t_map *map)
{
	char	**copy;

	if (map_check_shape(map))
		return (map_check_shape(map));
	map->start = map_get_pos(map, 'P');
	map->exit = map_get_pos(map, 'E');
	if (map->start.x == -1)
		return ("There is no starting position");
	if (map->exit.x == -1)
		return ("There is no exit");
	if (map_count(map, 'P') > 1)
		return ("There are multiple starting positions");
	if (map_count(map, 'E') > 1)
		return ("There are multiple exits");
	if (map_count(map, 'C') == 0)
		return ("There is no collectible");
	copy = ft_tabdup(map->data);
	if (copy == NULL)
		return ("");
	map_fill(map, map->start.x, map->start.y);
	if (map_count(map, 'P') || map_count(map, 'E') || map_count(map, 'C'))
		return ("There is no valid path");
	ft_tabclear(&map->data);
	map->data = copy;
	return (NULL);
}
