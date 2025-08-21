/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_square.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpatrici <gpatrici@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 12:37:55 by gpatrici          #+#    #+#             */
/*   Updated: 2025/08/19 12:17:03 by gpatrici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

// Initialize square with basic unfinished values.
// Useful for using less lines in larger functions.
t_square	init_square(int start_coords[2])
{
	t_square	result;

	result.start_x = start_coords[X];
	result.end_x = start_coords[X];
	result.start_y = start_coords[Y];
	result.end_y = start_coords[Y];
	return (result);
}

// Returns square size (changes "size" and returns the size value)
static int	get_square_size(t_square *square)
{
	return ((square->end_x - square->start_x + 1) * (square->end_y
			- square->start_y + 1));
}

// Is the square valid?
// (returns boolean value)
static int	valid_square(t_map *map, t_square *square)
{
	int	y_offset;
	int	x_offset;

	y_offset = 0;
	while (square->start_y + y_offset <= square->end_y)
	{
		x_offset = 0;
		while (square->start_x + x_offset <= square->end_x)
		{
			if (map->obstacle_locations[square->start_y + y_offset] != NULL)
			{
				if (map->obstacle_locations[square->start_y
						+ y_offset][square->start_x + x_offset] == 1)
					return (0);
			}
			x_offset++;
		}
		y_offset++;
	}
	return (1);
}

// Will iterate through all possible squares and look for the
// biggest possible square from start coordinates.
static t_square	get_biggest_square(t_map *map, int start_coords[2])
{
	int			max_size;
	t_square	result_square;
	t_square	temp_square;

	max_size = 0;
	result_square = init_square(start_coords);
	temp_square = init_square(start_coords);
	while (temp_square.end_y < map->height && temp_square.end_x < map->width)
	{
		if (valid_square(map, &temp_square)
			&& max_size < get_square_size(&temp_square) && temp_square.end_x
			- temp_square.start_x == temp_square.end_y - temp_square.start_y)
		{
			max_size = get_square_size(&temp_square);
			result_square = temp_square;
		}
		temp_square.end_x++;
		temp_square.end_y++;
	}
	return (result_square);
}

// Main function, returns an is_valid bool(or not) square (check has_obstacle)
// We are passing in max and coords[2] to save lines because NORMINETTE :/
void	find_square(t_map *map, t_square *result_square)
{
	t_square	temp_square;
	int			max;
	int			coords[2];

	max = 0;
	coords[X] = 0;
	coords[Y] = 0;
	while (coords[Y] < map->height)
	{
		coords[X] = 0;
		while (coords[X] < map->width)
		{
			temp_square = get_biggest_square(map, coords);
			if (get_square_size(&temp_square) > max)
			{
				*result_square = temp_square;
				max = get_square_size(result_square);
			}
			coords[X]++;
		}
		coords[Y]++;
	}
}
