/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:15:02 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/11/29 19:29:08 by mamelnyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	print_error(const char *msg)
{
	ft_putstr_fd((char *)"Error\n", 2);
	ft_putstr_fd((char *)msg, 2);
	ft_putchar_fd('\n', 2);
	return (1);
}
