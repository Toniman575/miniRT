/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/27 13:40:25 by asadik            #+#    #+#             */
/*   Updated: 2026/12/02 12:09:22 by sancuta          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/// TODO:	Should filename be in the state struct?

#include <mlx.h>
#include <stdio.h>

#include "utils.h"

static void	validate_scene_path(int argc, char *path)
{
	size_t	len;
	char	*basename;
	if (argc != 2)
	{
		handle_exit(NULL, (t_exit_data){"minirt",
			"wrong amount of parameters.\nUsage",
			"./minirt /path/to/scene.rt", EXIT_FAILURE});
	}
	basename = ft_strrchr(path, '/');
	if (!basename)
		basename = path;
	else
		++basename;
	len = ft_strlen(basename);
	if (len < 4 || ft_strncmp(basename + len - 3, ".rt", 4))
		handle_exit(NULL, (t_exit_data){"minirt", "parse_scene",
			"not a .rt file", EXIT_FAILURE});
}

int	main(int argc, char **argv)
{
	t_state	state;

	validate_scene_path(argc, argv[1]);
	init(&state, argv[1]);
	main_loop(&state);
	mlx_loop(state.mlx_ptr);
	handle_exit(&state, (t_exit_data){NULL, NULL, NULL, EXIT_SUCCESS});
}
