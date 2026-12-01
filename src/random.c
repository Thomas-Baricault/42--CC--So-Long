/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   random.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 11:57:48 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 12:01:39 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

unsigned int	get_random(void)
{
	static unsigned int	seed;

	if (seed == 0)
		seed = get_time();
	seed = (1103515245 * seed + 12345) % (1 << 31);
	return (seed);
}
