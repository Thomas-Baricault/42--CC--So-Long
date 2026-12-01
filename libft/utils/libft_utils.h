/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_utils.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:34:59 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/17 10:24:36 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_UTILS_H
# define LIBFT_UTILS_H

# include "../libft.h"

int		ft_choosei(int cond, int a, int b);
char	**ft_split(const char *s, char c);
void	*ft_ternary(int cond, void *a, void *b);

# ifndef GNL_BUFFER_SIZE
#  define GNL_BUFFER_SIZE 1
# endif

char	*get_next_line(int fd);

#endif
