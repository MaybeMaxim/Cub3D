/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:01:26 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/01 19:18:16 by maxim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* Imlement freeing of scene resources here */
void	free_scene(t_scene *scene)
{
	(void)scene;
}

#ifdef __linux__

void	destroy_mlx(void *mlx)
{
	if (mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
}

#else

void	destroy_mlx(void *mlx)
{
	(void)mlx;
}

#endif

int	destroy_game(t_game *game)
{
	int	i;

	if (game->frame.ptr)
		mlx_destroy_image(game->mlx, game->frame.ptr);
	i = 0;
	while (i < 4)
	{
		if (game->tex[i].ptr)
			mlx_destroy_image(game->mlx, game->tex[i].ptr);
		i++;
	}
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	destroy_mlx(game->mlx);
	free_scene(&game->scene);
	return (1);
}
