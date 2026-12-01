/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 13:58:42 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/16 15:35:34 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	exit_error(char *prefix, char *error)
{
	ft_putendl_fd("Error", 2);
	if (error && ft_strlen(error))
	{
		ft_putstr_fd(prefix, 2);
		ft_putstr_fd(": ", 2);
		ft_putendl_fd(error, 2);
	}
	else
		perror(prefix);
	exit(EXIT_SUCCESS);
	return ;
}

void	usage_error(void)
{
	ft_putendl_fd("Usage: ./so_long <map>", 2);
	exit(EXIT_SUCCESS);
	return ;
}
