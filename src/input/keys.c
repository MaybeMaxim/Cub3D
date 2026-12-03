/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <mamelnyk@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 05:31:04 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/03 06:08:53 by mamelnyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	map_keycode_to_index(int keycode)
{
	if (keycode == KC_W)
		return (KEY_W);
	else if (keycode == KC_A)
		return (KEY_A);
	else if (keycode == KC_S)
		return (KEY_S);
	else if (keycode == KC_D)
		return (KEY_D);
	else if (keycode == KC_LEFT)
		return (KEY_LEFT);
	else if (keycode == KC_RIGHT)
		return (KEY_RIGHT);
	else if (keycode == KC_ESC)
		return (KEY_ESC);
	else
		return (-1);
}

int	handle_key_release(int keycode, t_game *game)
{
	int	key_index;

	key_index = map_keycode_to_index(keycode);
	if (key_index < 0 || key_index >= KEY_COUNT || key_index == KEY_ESC)
		return (0);
	else
		game->player.keys[key_index] = false;
	return (0);
}

int	handle_key_press(int keycode, t_game *game)
{
	int	key_index;

	key_index = map_keycode_to_index(keycode);
	if (key_index < 0 || key_index >= KEY_COUNT)
		return (0);
	else if (key_index == KEY_ESC)
		close_game(game);
	else
		game->player.keys[key_index] = true;
	return (0);
}
