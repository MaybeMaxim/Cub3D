/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:12:55 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/11/29 23:18:31 by mamelnyk         ###   ########.fr       */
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
				&game->tex[i].bpp, &game->tex[i].line_len, &game->tex[i].endian);
		i++;
	}
	return (true);
}

bool	init_game(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (print_error("Failed to initialize MLX"));
	game->win = mlx_new_window(game->mlx, WIN_WIDTH, WIN_HEIGHT, "cub3D");
	if (!game->win)
		return (print_error("Failed to create window"));
	if (!init_textures(game))
		return (print_error("Failed to load textures"));
	return (true);
}
