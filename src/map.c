/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 14:58:15 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/17 18:15:20 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	map_zero(t_map *map)
{
	map->data = NULL;
	map->size = VEC_ZERO;
	map->start = VEC_ZERO;
	map->exit = VEC_ZERO;
	return ;
}

static char	*map_read(t_map *map, char *path)
{
	int		fd;
	char	*line;

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return ("");
	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		if (ft_strendswith(line, "\n"))
			line[ft_strlen(line) - 1] = '\0';
		ft_tabpush_back(&map->data, line);
		if (map->data == NULL)
			return (close(fd), free(line), "");
	}
	close(fd);
	return (NULL);
}

void	map_destroy(t_map **map)
{
	if (*map)
	{
		ft_tabclear(&(*map)->data);
		free(*map);
		*map = NULL;
	}
	return ;
}

char	*map_init(t_map **map, char *path)
{
	char	*error;

	if (!ft_strendswith(path, ".ber"))
		return ("Invalid file extension");
	path = ft_strjoin("maps/", path);
	if (path == NULL)
		return ("");
	*map = malloc(sizeof(t_map));
	if (*map == NULL)
		return (free(path), "");
	map_zero(*map);
	error = map_read(*map, path);
	free(path);
	if (error)
		return (map_destroy(map), error);
	error = map_check(*map);
	if (error)
		return (map_destroy(map), error);
	return (NULL);
}
