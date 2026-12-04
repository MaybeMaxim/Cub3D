/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   frame.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <mamelnyk@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 00:16:49 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/04 22:45:56 by mamelnyk         ###   ########.fr       */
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

static double	get_delta_time(t_game *game)
{
	struct timeval	tv;
	double			current_time;
	double			delta_time;

	gettimeofday(&tv, NULL);
	current_time = (double)tv.tv_sec + (double)tv.tv_usec * 1e-6;
	delta_time = current_time - game->last_time;
	game->last_time = current_time;
	if (delta_time < 0)
		delta_time = 0;
	if (delta_time > MAX_DELTA_TIME)
		delta_time = MAX_DELTA_TIME;
	return (delta_time);
}

int	render_frame(t_game *game)
{
	double	delta_time;

	delta_time = get_delta_time(game);
	update_player(game, delta_time);
	render_background(game);
	mlx_put_image_to_window(game->mlx, game->win, game->frame.ptr, 0, 0);
	return (0);
}
