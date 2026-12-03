/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <mamelnyk@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:16:49 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/03 04:01:23 by mamelnyk         ###   ########.fr       */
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

static void	fill_row_with_color(t_img *frame, int y, uint32_t color)
{
	int			x;
	uint32_t	*row;

	x = 0;
	if (frame->bpp == 32)
	{
		row = (uint32_t *)(frame->addr + y * frame->line_len);
		while (x < frame->width)
		{
			row[x] = color;
			x++;
		}
		return ;
	}
	while (x < frame->width)
	{
		put_pixel(frame, x, y, color);
		x++;
	}
}

static void	render_background(t_game *game)
{
	int	y;
	int	mid_y;

	y = 0;
	mid_y = game->frame.height / 2;
	while (y < mid_y)
	{
		fill_row_with_color(&game->frame, y, game->scene.ceiling_rgb);
		y++;
	}
	while (y < game->frame.height)
	{
		fill_row_with_color(&game->frame, y, game->scene.floor_rgb);
		y++;
	}
}

int	render_frame(t_game *game)
{
	render_background(game);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}
