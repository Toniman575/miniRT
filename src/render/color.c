/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 17:57:20 by asadik            #+#    #+#             */
/*   Updated: 2026/11/29 15:57:49 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "color.h"

#include "utils.h"
#include "config.h"

static bool	is_occluded(t_state *state, t_ray ray, double max_t)
{
	t_object	*objects;
	t_option	hit;
	uint16_t	i;
	uint16_t	max_objects;

	objects = (t_object *)state->objects.buf;
	max_objects = get_idx_from_offset(&state->objects, state->objects.offset);
	i = 0;
	while (++i < max_objects)
	{
		hit = intersect_object(&objects[i], &ray);
		if (hit.type == OT_INTERSECTION
			&& hit.value.intersection.t < max_t - EPSILON)
			return (true);
	}
	return (false);
}

static double	light_intensity(t_state *state, t_option *option, t_ray ray)
{
	t_intersection	x;
	t_ray			ray_to_light;
	double			len;
	double			intensity;
	double light_ratio = state->ambient.brightness + state->light.brightness;

	x = option->value.intersection;
	ray_to_light.origin = x.hitpoint;
	ray_to_light.dir = vec3_sub(state->light.pos, x.hitpoint);
	len = vec3_len(ray_to_light.dir);
	ray_to_light.dir = vec3_normalize(ray_to_light.dir);
	intensity = vec3_dot(get_normal_facing_ray(x, ray), ray_to_light.dir);
	if (intensity < EPSILON)
		return (0.);
	if (is_occluded(state, ray_to_light, len))
		return (0.);
	intensity *= state->light.brightness / light_ratio;
	return (intensity);
}

t_xcolor	x_color_from_color(t_color color)
{
	return (((t_xcolor)color.r << 16)
		| ((t_xcolor)color.g << 8)
		| (t_xcolor)color.b);
}



t_xcolor	get_color_from_ray(t_state *state, t_option option, t_ray ray)
{
	t_color	color;
	double	intensity;

	if (option.type == OT_NONE)
		return (0);
	color = option.value.intersection.object->color;
	intensity = light_intensity(state, &option, ray);
	double light_ratio = state->ambient.brightness + state->light.brightness;
	double a_r = ((double)state->ambient.color.r / 255.) * (state->ambient.brightness / light_ratio);
	double a_g = ((double)state->ambient.color.g / 255.) * (state->ambient.brightness / light_ratio);
	double a_b = ((double)state->ambient.color.b / 255.) * (state->ambient.brightness / light_ratio);
	double l_r = ((double)state->light.color.r / 255.) * intensity;
	double l_g = ((double)state->light.color.g / 255.) * intensity;
	double l_b = ((double)state->light.color.b / 255.) * intensity;
	t_color light_color = new_color(
	(a_r + l_r) * color.r,
	(a_g + l_g) * color.g,
	(a_b + l_b) * color.b);
	return (x_color_from_color(
		light_color));
}
