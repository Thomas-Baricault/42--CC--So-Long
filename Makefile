NAME = so_long

CC = cc
FLAGS = -Wall -Wextra -Werror -Iinclude -Ilibft -Iminilibx

LIBFT = libft/libft.a
MINILIBX = minilibx/libmlx.a

FILES =	animate.c \
		camera.c \
		collectible.c \
		enemy.c \
		entity.c \
		entity_move.c \
		entity_utils.c \
		errors.c \
		exit.c \
		game.c \
		game_utils.c \
		ghost.c \
		hooks.c \
		img.c \
		img_utils.c \
		map.c \
		map_check.c \
		map_utils.c \
		player.c \
		random.c \
		render.c \
		render_text.c \
		render_utils.c \
		simulate.c \
		so_long.c \
		spawn.c \
		time.c \
		vec.c

SRCS = $(addprefix src/, $(FILES))
OBJS = $(addprefix obj/, $(FILES:.c=.o))

$(NAME): $(OBJS) $(LIBFT) $(MINILIBX)
	$(CC) $(FLAGS) -o $(NAME) $(OBJS) -Llibft -lft -Lminilibx -lmlx -lXext -lX11

$(LIBFT):
	make -C libft all

$(MINILIBX):
	make -C minilibx all

obj/%.o: src/%.c | obj
	$(CC) $(FLAGS) -o $@ -c $<

obj:
	mkdir obj

all: $(NAME)

clean:
	make -C libft clean
	make -C minilibx clean
	rm -dfr obj

fclean: clean
	make -C libft fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
