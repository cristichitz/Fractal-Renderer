/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractal_solve.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdohanic <cdohanic@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 15:43:37 by cdohanic          #+#    #+#             */
/*   Updated: 2025/06/26 21:49:37 by cdohanic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "fractal.h"

float	ft_mandelbrot(t_complex c, int max_iterations)
{
	int			iteration;
	float		temp_real;
	float		log_zn;
	float		nu;
	t_complex	z;

	iteration = 0;
	z.real = c.real;
	z.imag = c.imag;
	while (iteration < max_iterations && z.real * z.real + z.imag * z.imag <= 4)
	{
		temp_real = z.real * z.real - z.imag * z.imag + c.real;
		z.imag = 2 * z.real * z.imag + c.imag;
		z.real = temp_real;
		iteration++;
	}
	log_zn = log(z.real * z.real + z.imag * z.imag) / 2.0;
	nu = log(log_zn / log(2.0)) / log(2.0);
	return ((float)iteration + 1 - nu);
}

float	ft_julia(t_complex z, float cx, float cy, int max_iterations)
{
	int			iteration;
	float		temp_real;
	float		log_zn;
	float		nu;

	iteration = 0;
	while (iteration < max_iterations && z.real * z.real + z.imag * z.imag <= 4)
	{
		temp_real = z.real * z.real - z.imag * z.imag + cx;
		z.imag = 2 * z.real * z.imag + cy;
		z.real = temp_real;
		iteration++;
	}
	log_zn = log(z.real * z.real + z.imag * z.imag) / 2.0;
	nu = log(log_zn / log(2.0)) / log(2.0);
	return ((float)iteration + 1 - nu);
}

int	colormap(float mu, int max_iter)
{
	unsigned char	r;
	unsigned char	g;
	unsigned char	b;
	float			t;

	t = mu / (float)max_iter;
	if (t > 1.0f)
		t = 1.0f;
	if (t < 0.0f)
		t = 0.0f;
	r = (unsigned char)(9 * (1 - t) * t * t * t * 255);
	g = (unsigned char)(12 * (1 - t) * (1 - t) * t * t * 255);
	b = (unsigned char)(9 * (1 - t) * (1 - t) * (1 - t) * t * 255);
	return (r << 16 | g << 8 | b);
}

float	map(float x, float in_max, float out_min, float out_max)
{
	return (out_min + x * (out_max - out_min) / in_max);
}

void	draw_mandelbrot(t_vars *vars)
{
	int			x;
	int			y;
	t_complex	c;
	float		iter;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			c.real = (map(x, WIDTH, -2.0, 2.0) * vars->zoom) + vars->shift_x;
			c.imag = (map(y, HEIGHT, 2.0, -2.0) * vars->zoom) + vars->shift_y;
			if (!ft_strncmp(vars->name, "mandelbrot", 10))
				iter = ft_mandelbrot(c, vars->max_iterations);
			else
				iter = ft_julia(c, vars->jx, vars->jy, vars->max_iterations);
			my_mlx_pixel_put(vars, x, y, colormap(iter, vars->max_iterations));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(vars->mlx, vars->win, vars->img, 0, 0);
}
