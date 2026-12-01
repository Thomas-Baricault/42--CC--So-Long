/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   img.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 14:47:33 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/17 18:15:31 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	img_add_alpha(t_image *img)
{
	t_vector	i;
	int			tmp;

	i.y = -1;
	while (++i.y < img->size.y)
	{
		i.x = -1;
		while (++i.x < img->size.x)
		{
			tmp = img_get(img, i);
			if (tmp == 0)
				img_set(img, i, 0xff000000);
		}
	}
	return ;
}

static void	img_zero(t_image *img)
{
	img->mlx_ptr = NULL;
	img->img_ptr = NULL;
	img->data = NULL;
	img->size = VEC_ZERO;
	img->bits_per_pixel = 0;
	img->line_size = 0;
	img->endian = 0;
	return ;
}

void	img_destroy(t_image **img)
{
	if (*img)
	{
		if ((*img)->img_ptr)
			mlx_destroy_image((*img)->mlx_ptr, (*img)->img_ptr);
		free(*img);
		*img = NULL;
	}
	return ;
}

char	*img_init_empty(t_game *game, t_image **img, int width, int height)
{
	*img = malloc(sizeof(t_image));
	if (img == NULL)
		return ("");
	img_zero(*img);
	(*img)->mlx_ptr = game->mlx_ptr;
	(*img)->img_ptr = mlx_new_image(game->mlx_ptr, width, height);
	(*img)->size = (t_vector){width, height};
	if ((*img)->img_ptr == NULL)
		return (img_destroy(img), "Failed to create the image");
	(*img)->data = mlx_get_data_addr((*img)->img_ptr, &(*img)->bits_per_pixel,
			&(*img)->line_size, &(*img)->endian);
	img_add_alpha(*img);
	return (NULL);
}

char	*img_init_from_file(t_game *game, t_image **img, char *path)
{
	char	*tmp;

	*img = malloc(sizeof(t_image));
	if (img == NULL)
		return ("");
	img_zero(*img);
	(*img)->mlx_ptr = game->mlx_ptr;
	tmp = ft_calloc(ft_strlen(path) + 14, sizeof(char));
	if (tmp == NULL)
		return (img_destroy(img), "");
	ft_strlcat(tmp, "textures/", -1);
	ft_strlcat(tmp, path, -1);
	ft_strlcat(tmp, ".xpm", -1);
	(*img)->img_ptr = mlx_xpm_file_to_image(game->mlx_ptr, tmp,
			&(*img)->size.x, &(*img)->size.y);
	free(tmp);
	if ((*img)->img_ptr == NULL)
		return (img_destroy(img), "Failed to open the image");
	(*img)->data = mlx_get_data_addr((*img)->img_ptr, &(*img)->bits_per_pixel,
			&(*img)->line_size, &(*img)->endian);
	img_add_alpha(*img);
	return (NULL);
}
