/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 17:57:20 by asadik            #+#    #+#             */
/*   Updated: 2026/11/30 18:48:23 by asadik           ###   ########.fr       */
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
	intensity *= state->light.brightness;
	return (intensity);
}

t_xcolor	x_color_from_color(t_color color)
{
	return (((t_xcolor)(color.r * 255.) << 16)
		| ((t_xcolor)(color.g * 255.) << 8)
		| (t_xcolor)(color.b * 255.));
}

t_xcolor	get_color_from_ray(t_state *state, t_option option, t_ray ray)
{
	t_color	color;
	double	intensity;
	t_color	ambient;
	t_color	light;

	if (option.type == OT_NONE)
		return (0);
	color = option.value.intersection.object->color;
	intensity = light_intensity(state, &option, ray);
	ambient.r = (state->ambient.color.r) * state->ambient.brightness;
	ambient.g = (state->ambient.color.g) * state->ambient.brightness;
	ambient.b = ((double)state->ambient.color.b) * state->ambient.brightness;
	light.r = ((double)state->light.color.r) * intensity;
	light.g = ((double)state->light.color.g) * intensity;
	light.b = ((double)state->light.color.b) * intensity;
	return (x_color_from_color(new_color(
				(ambient.r + light.r) * color.r,
				(ambient.g + light.g) * color.g,
				(ambient.b + light.b) * color.b)));
}
