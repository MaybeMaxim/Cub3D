/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxim <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:09:56 by maxim             #+#    #+#             */
/*   Updated: 2026/12/04 22:59:37 by mamelnyk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdint.h>
# include <stdbool.h>
# include <stdlib.h>
# include <math.h>
# include <sys/time.h>
# include "mlx.h"
# include "libft.h"

# define WIN_WIDTH 1280
# define WIN_HEIGHT 720

# define FOV_PLANE 0.66
# define ROTATION_SPEED 2.2
# define MOVE_SPEED 3.0
# define MIN_WALL_DIST 0.1
# define KEY_COUNT 7
# define TEX_COUNT 4
# define MAX_DELTA_TIME 0.05

# ifndef M_PI
#  define M_PI 3.14159265358979323846
# endif

/* Key codes */
# ifdef __linux__

#  define KC_W 119
#  define KC_A 97
#  define KC_S 115
#  define KC_D 100
#  define KC_LEFT 65361
#  define KC_RIGHT 65363
#  define KC_ESC 65307

# else

#  define KC_W 13
#  define KC_A 0
#  define KC_S 1
#  define KC_D 2
#  define KC_LEFT 123
#  define KC_RIGHT 124
#  define KC_ESC 53

# endif

/* Texture enum */
typedef enum e_tex_id
{
	TEX_NO = 0,
	TEX_SO = 1,
	TEX_WE = 2,
	TEX_EA = 3
}				t_tex_id;

typedef enum e_key_id
{
	KEY_W = 0,
	KEY_A = 1,
	KEY_S = 2,
	KEY_D = 3,
	KEY_LEFT = 4,
	KEY_RIGHT = 5,
	KEY_ESC = 6
}				t_key_id;

typedef struct s_scene
{
	char		**grid;					/* uses - ' ', '1', '0' */
	int			width;
	int			height;
	char		*tex_path[TEX_COUNT];	/* indexed by t_tex_id */
	uint32_t	floor_rgb;				/* 0x00RRGGBB */
	uint32_t	ceiling_rgb;			/* 0x00RRGGBB */
	int			spawn_x;				/* grid column */
	int			spawn_y;				/* grid row */
	char		spawn_dir;				/* 'N', 'S', 'E', 'W' */
}				t_scene;

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;			/* bits per pixel */
	int		line_len;
	int		endian;			/* 0 = little, 1 = big */
	int		width;
	int		height;
}				t_img;

typedef struct s_player
{
	double		pos_x;
	double		pos_y;
	double		dir_x;				/* normalized direction vector */
	double		dir_y;
	double		plane_x;			/* |plane| = 0.66 (~66 deg FOV) */
	double		plane_y;
	bool		keys[KEY_COUNT];	/* W, A, S, D, LEFT, RIGHT */
}				t_player;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	t_img		frame;
	t_img		tex[TEX_COUNT];
	t_scene		scene;
	t_player	player;
	double		last_time;
}				t_game;

// parser/parse_map.c
bool	parse_map(const char *filename, t_scene *scene);

// core/init.c
bool	init_game(t_game *game);

// core/loop.c
void	run_game_loop(t_game *game);

// core/cleanup.c
void	free_scene(t_scene *scene);
int		destroy_game(t_game *game);
int		close_game(t_game *game);

// core/error_handling.c
int		print_error(const char *msg);

// render/frame.c
void	put_pixel(t_img *frame, int x, int y, uint32_t color);
int		render_frame(t_game *game);

// input/keys.c
int		handle_key_press(int keycode, t_game *game);
int		handle_key_release(int keycode, t_game *game);

// input/move.c
void	update_player(t_game *game, double dt);

// input/rotate.c
void	rotate_player(t_player *player, double dt);

#endif
