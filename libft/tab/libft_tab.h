/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft_tab.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 18:34:59 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/15 16:06:50 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_TAB_H
# define LIBFT_TAB_H

# include "../libft.h"

void	ft_tabclear(char ***tab);
char	**ft_tabdup(char **tab);
void	ft_tabpush_back(char ***tab, char *s);
size_t	ft_tabsize(char **tab);

#endif
