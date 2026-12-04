/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:12:55 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/04 15:49:30 by mamelnyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static bool	init_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		game->tex[i].ptr = mlx_xpm_file_to_image(
				game->mlx,
				game->scene.tex_path[i],
				&game->tex[i].width,
				&game->tex[i].height);
		if (!game->tex[i].ptr)
			return (false);
		game->tex[i].addr = mlx_get_data_addr(
				game->tex[i].ptr,
				&game->tex[i].bpp,
				&game->tex[i].line_len,
				&game->tex[i].endian);
		if (!game->tex[i].addr)
			return (false);
		i++;
	}
	return (true);
}

static bool	init_frame(t_game *game)
{
	game->frame.width = WIN_WIDTH;
	game->frame.height = WIN_HEIGHT;
	game->frame.ptr = mlx_new_image(game->mlx, WIN_WIDTH, WIN_HEIGHT);
	if (!game->frame.ptr)
		return (false);
	game->frame.addr = mlx_get_data_addr(
			game->frame.ptr,
			&game->frame.bpp,
			&game->frame.line_len,
			&game->frame.endian);
	if (!game->frame.addr)
		return (false);
	return (true);
}

static void	init_direction(t_player *player, char spawn_dir)
{
	if (spawn_dir == 'N')
	{
		player->dir_x = 0;
		player->dir_y = -1;
	}
	else if (spawn_dir == 'S')
	{
		player->dir_x = 0;
		player->dir_y = 1;
	}
	else if (spawn_dir == 'E')
	{
		player->dir_x = 1;
		player->dir_y = 0;
	}
	else if (spawn_dir == 'W')
	{
		player->dir_x = -1;
		player->dir_y = 0;
	}
}

static void	init_player(t_game *game)
{
	game->player.pos_x = game->scene.spawn_x + 0.5;
	game->player.pos_y = game->scene.spawn_y + 0.5;
	init_direction(&game->player, game->scene.spawn_dir);
	ft_bzero(game->player.keys, sizeof(game->player.keys));
	game->player.plane_x = -game->player.dir_y * FOV_PLANE;
	game->player.plane_y = game->player.dir_x * FOV_PLANE;
}

bool	init_game(t_game *game)
{
	struct timeval	tv;

	game->mlx = mlx_init();
	if (!game->mlx)
		return (print_error("Failed to initialize MLX"), false);
	game->win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, "cub3D");
	if (!game->win)
		return (print_error("Failed to create window"), false);
	if (!init_textures(game))
		return (print_error("Failed to load textures"), false);
	if (!init_frame(game))
		return (print_error("Failed to create frame buffer"), false);
	init_player(game);
	gettimeofday(&tv, NULL);
	game->last_time = (double)tv.tv_sec + (double)tv.tv_usec * 1e-6;
	return (true);
}
