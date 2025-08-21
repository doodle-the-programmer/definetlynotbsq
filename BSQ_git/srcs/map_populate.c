/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_populate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgomes-b <dgomes-b@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 12:57:07 by dgomes-b          #+#    #+#             */
/*   Updated: 2025/08/19 10:32:22 by dgomes-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

// Count the amount of obstacles in a line.
static int	obstacles_counter(t_map *map, int line_start)
{
	int	obstacles_count;

	obstacles_count = 0;
	while (map->map_file[line_start] != '\n')
	{
		if (map->map_file[line_start] == map->obstacle)
		{
			obstacles_count++;
		}
		line_start++;
	}
	return (obstacles_count);
}

// Populate the obstacle_locations array with the obstacle's locations
static void	populate_line(t_map *map, int line_start,
		int lines_count)
{
	int	line_i;

	line_i = 0;
	while (line_i < map->width)
	{
		if (map->map_file[line_start] == map->obstacle)
		{
			map->obstacle_locations[lines_count][line_i] = 1;
		}
		else
		{
			map->obstacle_locations[lines_count][line_i] = 0;
		}
		line_start++;
		line_i++;
	}
}

// Given a valid map_file, allocate memory for the obstacle_locations array
// and populate each line with the obstacle's locations on that line.
void	populate_map(t_map *map)
{
	int	i;
	int	lines_count;
	int	line_start;
	int	obstacles_count;

	i = 0;
	while (map->map_file[i] >= '0' && map->map_file[i] <= '9')
		i++;
	i += 4;
	lines_count = 0;
	line_start = i;
	while (lines_count < map->height)
	{
		obstacles_count = obstacles_counter(map, line_start);
		if (obstacles_count == 0)
			map->obstacle_locations[lines_count] = NULL;
		else
		{
			map->obstacle_locations[lines_count] = malloc(sizeof(int)
					* map->width);
			populate_line(map, line_start, lines_count);
		}
		line_start += map->width + 1;
		lines_count++;
	}
}
