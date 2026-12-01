/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 11:45:14 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/16 11:47:03 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

t_vector	vec_add(t_vector a, t_vector b)
{
	return ((t_vector){a.x + b.x, a.y + b.y});
}

t_vector	vec_sub(t_vector a, t_vector b)
{
	return ((t_vector){a.x - b.x, a.y - b.y});
}

t_vector	vec_mul(t_vector a, int b)
{
	return ((t_vector){a.x * b, a.y * b});
}

t_vector	vec_div(t_vector a, int b)
{
	return ((t_vector){a.x / b, a.y / b});
}
