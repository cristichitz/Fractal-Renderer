/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   f_handlers.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdohanic <cdohanic@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 15:25:25 by cdohanic          #+#    #+#             */
/*   Updated: 2025/06/24 19:56:47 by cdohanic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "fractal.h"

int	close_handler(t_vars *fractal, int exit_code)
{
	if (fractal->img)
		mlx_destroy_image(fractal->mlx, fractal->img);
	if (fractal->win)
		mlx_destroy_window(fractal->mlx, fractal->win);
	if (fractal->mlx)
	{
		mlx_destroy_display(fractal->mlx);
		free(fractal->mlx);
	}
	exit(exit_code);
}

int	key_handler(int keysym, t_vars *fractal)
{
	if (keysym == XK_Escape)
		close_handler(fractal, EXIT_SUCCESS);
	else if (keysym == XK_Left)
		fractal->shift_x += (0.3 * fractal->zoom);
	else if (keysym == XK_Right)
		fractal->shift_x -= (0.3 * fractal->zoom);
	else if (keysym == XK_Up)
		fractal->shift_y += (0.3 * fractal->zoom);
	else if (keysym == XK_Down)
		fractal->shift_y -= (0.3 * fractal->zoom);
	else if (keysym == XK_equal)
		fractal->max_iterations += 10;
	else if (keysym == XK_minus)
		fractal->max_iterations -= 10;
	draw_mandelbrot(fractal);
	return (0);
}

int	mouse_handler(int button, int x, int y, t_vars *fractal)
{
	if (button == Button5)
		fractal->zoom *= 1.05;
	else if (button == Button4)
		fractal->zoom *= 0.95;
	draw_mandelbrot(fractal);
	return (0);
}

int	track_julia(int x, int y, t_vars *f)
{
	if (!ft_strncmp(f->name, "julia", 5))
	{
		f->jx = map(x, WIDTH, -2.0, 2.0) * f->zoom + f->shift_x;
		f->jy = map(y, HEIGHT, 2.0, -2.0) * f->zoom + f->shift_y;
		draw_mandelbrot(f);
	}
	return (0);
}

void	events_init(t_vars *vars)
{
	mlx_hook(vars->win, KeyPress, KeyPressMask, key_handler, vars);
	mlx_hook(vars->win, ButtonPress, ButtonPressMask, mouse_handler, vars);
	mlx_hook(vars->win, DestroyNotify,
		StructureNotifyMask, close_handler, vars);
	mlx_hook(vars->win, MotionNotify, PointerMotionMask, track_julia, vars);
}
