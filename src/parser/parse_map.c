/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mamelnyk <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 18:59:12 by mamelnyk          #+#    #+#             */
/*   Updated: 2026/12/03 02:06:32 by mamelnyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	tmp_map_init(t_scene *scene)
{
	static char	*tmp_grid[] = {
		"11111",
		"10001",
		"10001",
		"10001",
		"11111"
	};

	scene->grid = tmp_grid;
	scene->width = 5;
	scene->height = 5;
	scene->tex_path[TEX_NO] = "assets/north.xpm";
	scene->tex_path[TEX_SO] = "assets/south.xpm";
	scene->tex_path[TEX_WE] = "assets/west.xpm";
	scene->tex_path[TEX_EA] = "assets/east.xpm";
	scene->floor_rgb = 0x00AAAAAA;
	scene->ceiling_rgb = 0x00ADD8E6;
	scene->spawn_x = 2;
	scene->spawn_y = 2;
	scene->spawn_dir = 'N';
}

/* Implement map parsing logic here */
bool	parse_map(const char *filename, t_scene *scene)
{
	(void)filename;
	tmp_map_init(scene);
	return (true);
}
