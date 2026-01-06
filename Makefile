NAME = fractal
SRC = fractal.c f_handlers.c fractal_solve.c string_utils.c
OBJ := $(SRC:%.c=%.o)

MLX_DIR = /home/cdohanic/c_cursus/minilibx
CC = gcc

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -L$(MLX_DIR) -lmlx -L/usr/lib -I$(MLX_DIR) -lXext -lX11 -lm -lz -o $(NAME)

%.o: %.c
	$(CC) -I/usr/include -I$(MLX_DIR) -O3 -c $< -o $@
clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
