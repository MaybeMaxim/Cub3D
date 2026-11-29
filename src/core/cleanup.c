/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 19:01:26 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/11/29 22:54:43 by mamelnyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_scene(t_scene *scene)
{
	// Imlement freeing of scene resources here
}

int		destroy_game(t_game *game)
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
	#ifdef __linux__
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	#endif
	free_scene(&game->scene);
	return (1);
}
