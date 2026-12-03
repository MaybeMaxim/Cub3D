/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <mamelnyk@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 07:06:28 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/03 23:40:18 by mamelnyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	rotate_vector(double *vx, double *vy, double angle)
{
	double	old_vx;
	double	sin_a;
	double	cos_a;

	sin_a = sin(angle);
	cos_a = cos(angle);
	old_vx = *vx;
	*vx = old_vx * cos_a - *vy * sin_a;
	*vy = old_vx * sin_a + *vy * cos_a;
}

static void	update_plane(t_player *player)
{
	player->plane_x = -player->dir_y * FOV_PLANE;
	player->plane_y = player->dir_x * FOV_PLANE;
}

static void	rotate_player(t_player *player, double dt)
{
	double	rotation_angle;

	rotation_angle = (player->keys[KEY_RIGHT] - player->keys[KEY_LEFT])
		* ROTATION_SPEED * dt;
	if (rotation_angle == 0)
		return ;
	rotate_vector(&player->dir_x, &player->dir_y, rotation_angle);
	update_plane(player);
}

void	update_player(t_game *game, double dt)
{
	rotate_player(&game->player, dt);
}
