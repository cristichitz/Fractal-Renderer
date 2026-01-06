/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractal.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdohanic <cdohanic@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/12 15:16:44 by cdohanic          #+#    #+#             */
/*   Updated: 2025/06/24 20:00:53 by cdohanic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTAL_H
# define FRACTAL_H

# include <mlx.h>
# include <unistd.h>
# include <math.h>
# include <stdlib.h>
# include <stdio.h>
# include <X11/X.h>
# include <X11/keysym.h>

# define WIDTH 1000
# define HEIGHT 1000
# define ERROR_MESSAGE "Available parameters:\nmandelbrot\njulia <v1> <v2>\n"

typedef struct s_vars
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	char	*name;
	int		line_length;
	int		bpp;
	int		endian;
	float	shift_x;
	float	shift_y;
	float	center_x;
	float	center_y;
	float	zoom;
	int		max_iterations;
	float	jx;
	float	jy;
}	t_vars;

typedef struct s_complex
{
	float	real;
	float	imag;
}	t_complex;

int		close_handler(t_vars *fractal, int exit_code);
int		key_handler(int keysym, t_vars *fractal);
int		mouse_handler(int button, int x, int y, t_vars *fractal);
void	data_init(t_vars *fractal);
void	events_init(t_vars *vars);
void	draw_mandelbrot(t_vars *vars);
void	draw_mandelbrot(t_vars *vars);
void	my_mlx_pixel_put(t_vars *fractal, int x, int y, int color);
float	strtofloat(char *s);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
void	ft_putstr_fd(char *s, int fd);
float	map(float x, float in_max, float out_min, float out_max);
#endif
