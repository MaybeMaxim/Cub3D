/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <mamelnyk@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:16:49 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/03 01:06:38 by mamelnyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	put_pixel(t_img *frame, int x, int y, uint32_t color)
{
	char	*dst;

	if (!frame || !frame->addr)
		return ;
	if (x < 0 || x >= frame->width || y < 0 || y >= frame->height)
		return ;
	dst = frame->addr + (y * frame->line_len + x * (frame->bpp / 8));
	*(uint32_t *)dst = color;
}
