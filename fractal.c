/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractal.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdohanic <cdohanic@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 13:56:37 by cdohanic          #+#    #+#             */
/*   Updated: 2025/06/24 19:56:30 by cdohanic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "fractal.h"

void	my_mlx_pixel_put(t_vars *f, int x, int y, int color)
{
	char	*pixel;

	if (x < WIDTH && x >= 0 && y < HEIGHT && y >= 0)
	{
		pixel = f->addr + (y * f->line_length + x * (f->bpp / 8));
		*(unsigned int *)pixel = color;
	}
}

void	data_init(t_vars *fractal)
{
	fractal->shift_x = 0.0;
	fractal->shift_y = 0.0;
	fractal->max_iterations = 20;
	fractal->zoom = 1.0;
}

int	fractal_init(t_vars *f)
{
	f->mlx = mlx_init();
	if (f->mlx == NULL)
		return (0);
	f->win = mlx_new_window(f->mlx, WIDTH, HEIGHT, "Fractal");
	if (f->win == NULL)
		return (0);
	f->img = mlx_new_image(f->mlx, WIDTH, HEIGHT);
	if (f->img == NULL)
		return (0);
	f->addr = mlx_get_data_addr(f->img, &f->bpp, &f->line_length, &f->endian);
	if (f->addr == NULL)
		return (0);
	data_init(f);
	events_init(f);
	return (1);
}

int	main(int argc, char *argv[])
{
	t_vars	f;

	if ((argc == 2 && !ft_strncmp(argv[1], "mandelbrot", 10))
		|| (argc == 4 && !ft_strncmp(argv[1], "julia", 5)))
	{
		f.name = argv[1];
		if (argc > 2)
		{
			f.jx = strtofloat(argv[2]);
			f.jy = strtofloat(argv[3]);
		}
		if (fractal_init(&f) != 1)
			close_handler(&f, EXIT_FAILURE);
		draw_mandelbrot(&f);
		mlx_loop(f.mlx);
	}
	else
	{
		ft_putstr_fd(ERROR_MESSAGE, 0);
		exit(EXIT_FAILURE);
	}
	return (0);
}
