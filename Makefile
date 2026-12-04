NAME = cub3D

# Src files
SRC = src/core/main.c \
		src/core/init.c \
		src/core/loop.c \
		src/core/cleanup.c \
		src/core/error_handling.c \
		src/parser/parse_map.c \
		src/render/frame.c \
		src/input/keys.c \
		src/input/move.c \
		src/input/rotate.c \

# Headers
HEADERS = $(HEADERS_DIR)/cub3d.h \

# -- Directories --

# Libft
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

# Headers
HEADERS_DIR = include

# Sources
SRC_DIR = src

# Obj
OBJ_DIR = obj

# -----------------

# Object files
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Flags
CC = cc
CFLAGS = -Wall -Wextra -Werror
DFLAGS = -g3
MAKE_FLAGS = --silent --no-print-directory

# Minilibx
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S), Darwin)
	MLX_DIR   = mlx_mac
	MLX       = $(MLX_DIR)/libmlx.a
	MLX_FLAGS = -L$(MLX_DIR) -lmlx -framework OpenGL -framework AppKit -lm
else
	MLX_DIR   = mlx_linux
	MLX       = $(MLX_DIR)/libmlx.a
	MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lz
endif

# Colors
GREEN	= \033[38;5;84m
YELLOW	= \033[38;5;227m
RED		= \033[38;5;9m
BLUE	= \033[38;5;75m
BOLD	= \033[1m
RESET   = \033[0m
UP		= "\033[A""\033[K"

.SILENT:

all:		$(NAME)
			echo "$(GREEN) ✨ $(NAME) is up to date!$(RESET)"

$(NAME):	$(LIBFT) $(OBJ_DIR) $(OBJ) $(MLX)
			echo "$(YELLOW) 🔧 Compiling ... $(NAME)$(RESET)"
			$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX_FLAGS) -I$(MLX_DIR) -I$(LIBFT_DIR) -I$(HEADERS_DIR) -o $(NAME)
			printf $(UP)
			echo "$(GREEN) ✅ Built $(NAME)$(RESET)"

$(MLX):
			echo "$(YELLOW) 🔧 Checking ... $(MLX_DIR)$(RESET)"
			make $(MAKE_FLAGS) -C $(MLX_DIR) 2>/dev/null
			printf $(UP)
			echo "$(GREEN) ✅ $(MLX_DIR) is up to date$(RESET)"

$(LIBFT):	FORCE
			echo "$(YELLOW) 🔧 Checking ... $(LIBFT_DIR)$(RESET)"
			make $(MAKE_FLAGS) libft.a -C $(LIBFT_DIR)
			printf $(UP)
			echo "$(GREEN) ✅ $(LIBFT_DIR) is up to date$(RESET)"

$(OBJ_DIR):
			mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
			mkdir -p $(dir $@)
			echo "$(YELLOW) 🔧 Compiling ... $<$(RESET)"
			$(CC) $(CFLAGS) $(DFLAGS) -I$(MLX_DIR) -I$(LIBFT_DIR) -I$(HEADERS_DIR) -c $< -o $@
			printf $(UP)

clean:
			echo "$(RED) 🧹 Cleaning object files ...$(RESET)"
			rm -f $(OBJ)
			make clean $(MAKE_FLAGS) -C $(LIBFT_DIR)
			printf $(UP)
			echo "$(GREEN) 🗑️✨ Removed all object files$(RESET)"

fclean:
			echo "$(RED) 🧹 Deep cleaning project ...$(RESET)"
			rm -f $(OBJ) $(NAME)
			make fclean $(MAKE_FLAGS) -C $(LIBFT_DIR)
			printf $(UP)
			echo "$(GREEN) 🧽 Deep cleaning is complete$(RESET)"

re:
			echo "$(BLUE) 🔄 Rebuilding everything ...$(RESET)"
			make $(MAKE_FLAGS) fclean
			printf $(UP)
			make $(MAKE_FLAGS) all

.PHONY: all clean fclean re allclean FORCE

