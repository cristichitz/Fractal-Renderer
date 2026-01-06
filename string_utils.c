/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdohanic <cdohanic@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 12:45:50 by cdohanic          #+#    #+#             */
/*   Updated: 2025/06/21 20:25:28 by cdohanic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "fractal.h"

void	ft_putstr_fd(char *s, int fd)
{
	while (*s)
	{
		if (write(fd, s, 1) == -1)
		{
			perror("write");
			return ;
		}
		s++;
	}
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n)
	{
		if ((unsigned char)s1[i] != (unsigned char)s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		if (s1[i] == '\0' || s2[i] == '\0')
			break ;
		i++;
	}
	return (0);
}

float	ft_fract_part(char *s)
{
	float	fract_part;
	float	pow;

	fract_part = 0;
	pow = 1;
	while (*s >= '0' && *s <= '9')
	{
		pow /= 10;
		fract_part = fract_part + (*s - 48) * pow;
		s++;
	}
	return (fract_part);
}

float	strtofloat(char *s)
{
	long	int_part;
	float	fract_part;
	int		sign;
	float	pow;

	int_part = 0;
	fract_part = 0;
	sign = 1;
	pow = 1;
	if ('-' == *s)
	{
		sign = -sign;
		s++;
	}
	while (*s != '.' && *s && (*s >= '0' && *s <= '9'))
		int_part = (int_part * 10) + (*s++ - 48);
	if (*s == '.')
	{
		s++;
		fract_part = ft_fract_part(s);
	}
	return ((int_part + fract_part) * sign);
}
