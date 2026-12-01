/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 18:39:53 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/01 17:55:15 by maxim            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
		return (print_error("Usage: ./cub3d <map_file>"));
	ft_bzero(&game, sizeof(t_game));
	if (!parse_map(argv[1], &game.scene))
		return (destroy_game(&game));
	if (!init_game(&game))
		return (destroy_game(&game));
	run_game_loop(&game);
	destroy_game(&game);
	return (0);
}
