/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 16:11:08 by asadik            #+#    #+#             */
/*   Updated: 2026/12/02 18:38:15 by sancuta          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STATE_H
# define STATE_H

# include "arena.h"
# include "window.h"
# include "scene.h"

typedef struct s_state
{
	t_win_data	win;
	t_img_data	img;
	void		*mlx_ptr;
	t_arena		objects;
	t_light		light;
	t_ambient	ambient;
	t_camera	camera;
	int			scene_fd;
	bool		redraw;
}	t_state;

#endif
