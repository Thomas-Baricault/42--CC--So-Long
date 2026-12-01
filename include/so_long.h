/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 15:38:34 by tbaricau          #+#    #+#             */
/*   Updated: 2025/11/19 13:37:21 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>

# include "libft.h"
# include "mlx.h"
# include "mlx_int.h"

# define WINDOW_WIDTH			800
# define WINDOW_HEIGHT			600

# define FRAMES_PER_SEC			60
# define ANIMATIONS_PER_SEC		8
# define SIMULATIONS_PER_SEC    15
# define SPAWN_INTERVAL			4

# define UNIT					16
# define UI_SCALE				2
# define FRAMES_PER_ANIMATION	4
# define MIN_ZOOM				1

# define MAX_N_ENEMIES			20
# define PLAYER_SPEED			4

# define K_A		97
# define K_D		100
# define K_Q		113
# define K_S		115
# define K_W		119
# define K_Z		122
# define K_LEFT		65361
# define K_UP		65362
# define K_RIGHT	65363
# define K_DOWN		65364

# define K_MOVEUP		K_UP
# define K_MOVEDOWN		K_DOWN
# define K_MOVELEFT		K_LEFT
# define K_MOVERIGHT	K_RIGHT

enum e_gamestate
{
	GS_BEGIN,
	GS_PLAY,
	GS_WIN,
	GS_LOSE,
};

enum e_elements
{
	EL_CHARS,
	EL_FLOOR,
	EL_WALL,
	EL_EXIT,
	EL_COLLECTIBLE,
	EL_PLAYER,
	EL_GHOST,
	EL_N,
};

enum e_spriteanim
{
	SA_SUMMON,
	_SA_SUMMON_0,
	SA_STAND,
	SA_DIE,
	SA_MOVEDOWN,
	SA_MOVEUP,
	SA_MOVELEFT,
	SA_MOVERIGHT,
	SA_EXIT,
	_SA_EXIT_0,
};

enum e_actions
{
	AC_MOVEUP		= (1 << 0),
	AC_MOVEDOWN		= (1 << 1),
	AC_MOVELEFT		= (1 << 2),
	AC_MOVERIGHT	= (1 << 3),
	AC_DIE			= (1 << 4),
};

typedef struct s_vector
{
	int	x;
	int	y;
}	t_vector;

# define VEC_ZERO	((t_vector){0, 0})
# define VEC_ONES	((t_vector){1, 1})
# define VEC_UP		((t_vector){0, -1})
# define VEC_DOWN	((t_vector){0, 1})
# define VEC_LEFT	((t_vector){-1, 0})
# define VEC_RIGHT	((t_vector){1, 0})
# define VEC_WIN	((t_vector){WINDOW_WIDTH, WINDOW_HEIGHT})

typedef struct s_image
{
	void		*mlx_ptr;
	void		*img_ptr;
	char		*data;
	t_vector	size;
	int			bits_per_pixel;
	int			line_size;
	int			endian;
}	t_image;

typedef struct s_sprite
{
	t_vector	pos;
	int			type;
	int			anim;
	int 		scale;
}	t_sprite;

typedef struct s_camera
{
	t_vector	pos;
	int			zoom;
}	t_camera;

typedef struct s_map
{
	char		**data;
	t_vector	size;
	t_vector	start;
	t_vector	exit;
}	t_map;

typedef struct s_entity
{
	int				type;
	t_vector		pos;
	unsigned char	actions;
	int				anim;
	int				anim_frame;
}	t_entity;

typedef struct s_game
{
	void			*mlx_ptr;
	void			*win_ptr;
	t_image			*buffer;
	t_camera		camera;
	t_map			*map;
	t_image			*spritesheets[EL_N];
	t_entity		*player;
	t_entity		*exit;
	t_list			*collectibles;
	t_list			*enemies;
	long			last_frame;
	long			last_animation;
	long			last_simulation;
	long			last_count_down;
	long			last_spawn;
	unsigned int	count_down;
	int				move_count;
	int				state;
}	t_game;

void			animate(t_game *game, long now);

void			camera_center(t_game *game, t_vector pos);
void			camera_setup(t_game *game);
void			camera_simulate(t_game *game);
t_vector		camera_transform(t_game *game, t_vector pos);

void			collectible_destroy(t_game *game, t_entity *collectible);
int				collectible_simulate(t_game *game, t_entity *collectible);
char			*collectible_summon(t_game *game, t_vector pos);

void			enemy_destroy(t_game *game, t_entity *enemy);
int				enemy_simulate(t_game *game, t_entity *enemy);
char			*enemy_summon(t_game *game, int type, t_vector pos);

void			entity_destroy(t_entity **entity);
char			*entity_init(t_entity **entity, int type, t_vector pos);

int				entity_move_down(t_game *game, t_entity *entity, int speed,
					int ghost);
int				entity_move_left(t_game *game, t_entity *entity, int speed,
					int ghost);
int				entity_move_right(t_game *game, t_entity *entity, int speed,
					int ghost);
int				entity_move_up(t_game *game, t_entity *entity, int speed,
					int ghost);

int				entity_contact(t_entity *a, t_entity *b);
int				entity_is_dead(t_entity *entity);
int				entity_is_in_anim(t_entity *entity);
int				entity_move(t_game *game, t_entity *entity, int speed,
					int ghost);
void			entity_set_anim(t_entity *entity, int anim);

void			exit_error(char *prefix, char *error);
void			usage_error(void);

char			*exit_summon(t_game *game);

void			game_destroy(t_game **game);
void			game_init(t_game **game, char *path);

void			game_load(t_game **game, char *path);
void			game_set_state(t_game *game, int state);

void			ghost_simulate(t_game *game, t_entity *ghost);

int				close_hook(t_game *game);
int				key_press_hook(int code, t_game *game);
int				key_release_hook(int code, t_game *game);
int				loop_hook(t_game *game);
int				mouse_hook(int button, int x, int y, t_game *game);

void			img_destroy(t_image **img);
char			*img_init_empty(t_game *game, t_image **img, int width,
					int height);
char			*img_init_from_file(t_game *game, t_image **img, char *path);

int				img_get(t_image *img, t_vector pos);
void			img_set(t_image *img, t_vector pos, int color);

void			map_destroy(t_map **map);
char			*map_init(t_map **map, char *path);

char			*map_check(t_map *map);

int				map_count(t_map *map, char component);
char			map_get(t_map *map, t_vector pos);
void			map_render(t_game *game);
void			map_set(t_map *map, t_vector pos, char component);

void			player_simulate(t_game *game);
char			*player_summon(t_game *game, t_vector pos);

unsigned int	get_random(void);

void			render(t_game *game, long now);

t_vector		render_nbr(t_game *game, t_vector pos, int scale,
					unsigned int nbr);
void			render_str(t_game *game, t_vector pos, int scale,
					const char *s);
void			render_str_center(t_game *game, t_vector pos, int scale,
					const char *s);

void			render_clear(t_game *game);
void			render_pixel(t_game *game, t_vector pos, int scale, int color);
void			render_sprite(t_game *game, t_sprite sprite);
void			render_update(t_game *game);

void			simulate(t_game *game, long now);

void			spawn(t_game *game, long now);

long			get_time(void);

t_vector		vec_add(t_vector a, t_vector b);
t_vector		vec_sub(t_vector a, t_vector b);
t_vector		vec_mul(t_vector a, int b);
t_vector		vec_div(t_vector a, int b);

#endif
