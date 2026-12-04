/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <mamelnyk@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 07:06:28 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/04 23:09:07 by mamelnyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	calculate_movement_vector(t_player *player,
			double *mv_x, double *mv_y, double dt)
{
	double	forward;
	double	strafe;
	double	len;

	forward = (player->keys[KEY_W] - player->keys[KEY_S]);
	strafe = (player->keys[KEY_D] - player->keys[KEY_A]);
	if (forward == 0 && strafe == 0)
	{
		*mv_x = 0;
		*mv_y = 0;
		return ;
	}
	*mv_x = player->dir_x * forward - player->dir_y * strafe;
	*mv_y = player->dir_y * forward + player->dir_x * strafe;
	len = sqrt(*mv_x * *mv_x + *mv_y * *mv_y);
	if (len == 0)
		return ;
	*mv_x = (*mv_x / len) * MOVE_SPEED * dt;
	*mv_y = (*mv_y / len) * MOVE_SPEED * dt;
}

static void	apply_collision(t_game *game, double mv_x, double mv_y)
{
	double	new_x;
	double	new_y;

	new_x = game->player.pos_x + mv_x;
	new_y = game->player.pos_y + mv_y;
	if (new_x < MIN_WALL_DIST)
		new_x = MIN_WALL_DIST;
	if (new_y < MIN_WALL_DIST)
		new_y = MIN_WALL_DIST;
	if (new_x >= game->scene.width - MIN_WALL_DIST)
		new_x = game->scene.width - MIN_WALL_DIST;
	if (new_y >= game->scene.height - MIN_WALL_DIST)
		new_y = game->scene.height - MIN_WALL_DIST;
	game->player.pos_x = new_x;
	game->player.pos_y = new_y;
}

static void	apply_movement(t_game *game, double dt)
{
	double	mv_x;
	double	mv_y;

	calculate_movement_vector(&game->player, &mv_x, &mv_y, dt);
	if (mv_x == 0 && mv_y == 0)
		return ;
	apply_collision(game, mv_x, mv_y);
}

void	update_player(t_game *game, double dt)
{
	rotate_player(&game->player, dt);
	apply_movement(game, dt);
}
