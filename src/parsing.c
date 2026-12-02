/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/01 21:38:43 by sancuta           #+#    #+#             */
/*   Updated: 2026/12/02 18:41:43 by sancuta          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"
#include "libft.h"
#include "get_next_line.h"
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

#ifdef DEBUG
# include <stdio.h>
#endif

# define EUNEXPECTED "Unexpected scene format\n"

int	ft_open(t_state *state, char *path, int oflag)
{
	int		fd;
	while (true)
	{
		errno = 0;
		fd = open(path, oflag);
		if (fd >= 0)
			break;
		else if (errno != EINTR)
			handle_exit(state, (t_exit_data){"minirt", "parse_scene",
				strerror(errno), EXIT_FAILURE});
	}
	return (fd);
}

double	parse_double(t_state *state, char **src, double min, double max)
{
	double	ret;
	size_t	n;

	n = sig_double_strlen(*src); // TODO: check that we accept one 0 at the beginning before the '.'
	if (n > 16)
		handle_exit(state, (t_exit_data){"minirt", "parse_double",
			strerror(ERANGE), EXIT_FAILURE});
	errno = 0;
	ret = ft_atod(src);
	if (ret < min || ret > max)
		handle_exit(state, (t_exit_data){"minirt", "parse_double",
			strerror(ERANGE), EXIT_FAILURE});
	*src += n;
	return (ret);
}

uint8_t	parse_int(t_state *state, char **src, size_t min, size_t max)
{
	int32_t	ret;
	size_t	n;

	n = sig_digits_strlen(*src);
	if (n > 3)
		handle_exit(state, (t_exit_data){"minirt", "parse_int",
			strerror(ERANGE), EXIT_FAILURE});
	errno = 0;
	ret = ft_atoi(*src);
	if (errno == EINVAL)
		handle_exit(state, (t_exit_data){"minirt", "parse_int",
			strerror(errno), EXIT_FAILURE});
	if (ret < min || ret > max)
		handle_exit(state, (t_exit_data){"minirt", "parse_int",
			strerror(ERANGE), EXIT_FAILURE});
	*src += n;
	return (ret);
}

char	*expect_char(t_state *state, char **src, char c)
{
	if (**src != c)
		handle_exit(state, (t_exit_data){"minirt", "expect_char",
			EUNEXPECTED, EXIT_FAILURE});
	return (++*src);
}

char	*expect_char_type(t_state *state, char **src, int (*f)(int))
{
	if (!f(**src))
		handle_exit(state, (t_exit_data){"minirt", "expect_char_type",
			EUNEXPECTED, EXIT_FAILURE});
	return (++*src);
}

void	parse_ambient(t_state *state, char **line, uint8_t *mask)
{
	*mask |= 0x1;
	state->ambient.brightness = parse_double(state, line, 0., 1.);
	*line = expect_char_type(state, line, ft_isblank);
	state->ambient.color.r = (double)parse_int(state, line, 0, 255);
	*line = expect_char(state, line, ',');
	state->ambient.color.g = (double)parse_int(state, line, 0, 255);
	*line = expect_char(state, line, ',');
	state->ambient.color.b = (double)parse_int(state, line, 0, 255);
	while (ft_isblank(**line))
		++*line;
	*line = expect_char_type(state, line, ft_isnewline);
}

void	parse_camera(t_state *state, char **line, uint8_t *mask)
{
	*mask |= 0x2;
	state->camera.pos.x = parse_double(state, line, MIN_POS, MAX_POS);
	*line = expect_char(state, line, ',');
	state->camera.pos.y = parse_double(state, line, MIN_POS, MAX_POS);
	*line = expect_char(state, line, ',');
	state->camera.pos.z = parse_double(state, line, MIN_POS, MAX_POS);
	*line = expect_char_type(state, line, ft_isblank);
	state->camera.dir.x = parse_double(state, line, -1., 1.);
	*line = expect_char(state, line, ',');
	state->camera.dir.y = parse_double(state, line, -1., 1.);
	*line = expect_char(state, line, ',');
	state->camera.dir.z = parse_double(state, line, -1., 1.);
	*line = expect_char_type(state, line, ft_isblank);
	state->camera.fov = (double)parse_int(state, line, 0, 180);
	while (ft_isblank(**line))
		++*line;
	*line = expect_char_type(state, line, ft_isnewline);
}

void	parse_light(t_state *state, char **line, uint8_t *mask)
{
	*mask |= 0x4;
	state->light.pos.x = parse_double(state, line, MIN_POS, MAX_POS);
	*line = expect_char(state, line, ',');
	state->light.pos.y = parse_double(state, line, MIN_POS, MAX_POS);
	*line = expect_char(state, line, ',');
	state->light.pos.z = parse_double(state, line, MIN_POS, MAX_POS);
	*line = expect_char_type(state, line, ft_isblank);
	state->light.brightness = parse_double(state, line, 0., 1.);
	*line = expect_char_type(state, line, ft_isblank);
	state->light.color.r = (double)parse_int(state, line, 0, 255);
	*line = expect_char(state, line, ',');
	state->light.color.g = (double)parse_int(state, line, 0, 255);
	*line = expect_char(state, line, ',');
	state->light.color.b = (double)parse_int(state, line, 0, 255);
	*line = expect_char_type(state, line, ft_isblank);
	while (ft_isblank(**line))
		++*line;
	*line = expect_char_type(state, line, ft_isnewline);
}

void	parse_scene(t_state *state, char *path)
{
	char	*line;
	char	*cur;
	uint8_t	mask;		// 0b00000 0 0 0
						//         L C A
	state->scene_fd = ft_open(state, path, O_RDONLY);
	mask = 0;
	while (true)
	{
		line = get_next_line(state->scene_fd);
		if (!line)
			break ;
		cur = line;
		while (ft_isblank(*cur))
			++cur;
		if (*cur == 'A')
		{
			if (mask & 0x1)
				handle_exit(state, (t_exit_data){"minirt", "parse_scene",
					EUNEXPECTED, EXIT_FAILURE});
			expect_char_type(state, &cur, ft_isblank);
			parse_ambient(state, &cur, &mask);
		}
		else if (*cur == 'C')
		{
			if (mask & 0x2)
				handle_exit(state, (t_exit_data){"minirt", "parse_scene",
					EUNEXPECTED, EXIT_FAILURE});
			expect_char_type(state, &cur, ft_isblank);
			parse_camera(state, &cur, &mask);
		}
		else if (*cur == 'L')
		{
			if (mask & 0x4)
				handle_exit(state, (t_exit_data){"minirt", "parse_scene",
					EUNEXPECTED, EXIT_FAILURE});
			expect_char_type(state, &cur, ft_isblank);
			parse_light(state, &cur, &mask);
		}
		free(line);
	}
	close(state->scene_fd);
	state->scene_fd = -1;
}
