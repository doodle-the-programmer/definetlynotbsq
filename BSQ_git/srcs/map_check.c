/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgomes-b <dgomes-b@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 12:59:26 by dgomes-b          #+#    #+#             */
/*   Updated: 2025/08/19 14:38:08 by dgomes-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

// If a map check error, free the memory where map_file is stored and
// trigger the error function.
static int	map_check_characters_error(char *map_file)
{
	free(map_file);
	return (error(2));
}

// Check if the empty, obstacle and full characters are valid and, if so,
// assign them to the correct variables.
static int	map_check_characters(t_map *map, int i)
{
	if ((map->map_file[i] < '0' || map->map_file[i] > '9')
		&& (map->map_file[i] >= 32 && map->map_file[i] <= 126))
		map->empty = map->map_file[i];
	else
		return (map_check_characters_error(map->map_file));
	i++;
	if ((map->map_file[i] != '\0' && map->map_file[i] != map->empty)
		&& (map->map_file[i] >= 32 && map->map_file[i] <= 126))
		map->obstacle = map->map_file[i];
	else
		return (map_check_characters_error(map->map_file));
	i++;
	if (map->map_file[i] != '\0' && (map->map_file[i] != map->empty
			&& map->map_file[i] != map->obstacle) && (map->map_file[i] >= 32
			&& map->map_file[i] <= 126))
		map->full = map->map_file[i];
	else
		return (map_check_characters_error(map->map_file));
	i++;
	if (map->map_file[i] != '\n')
		return (map_check_characters_error(map->map_file));
	return (1);
}

// Check if a given line only has the allowed characters (empty and
// obstacle) and, if not, trigger an error.
static int	lines_check(t_map *map, int i, int has_empty, int has_obstacle)
{
	int	line_chars;
	int	lines_counted;

	line_chars = 0;
	lines_counted = 0;
	while (map->map_file[i] != '\0')
	{
		if (map->map_file[i] == '\n')
		{
			if (line_chars != map->width)
				return (error(2));
			line_chars = 0;
			lines_counted++;
		}
		else if (map->map_file[i] == map->obstacle)
		{
			has_obstacle = 1;
			line_chars++;
		}
		else if (map->map_file[i] == map->empty)
		{
			has_empty = 1;
			line_chars++;
		}
		else
			return (error(2));
		i++;
	}
	if (lines_counted != map->height || (has_empty == 0 || has_obstacle == 0))
		return (error(2));
	return (1);
}

// Check if the given map has the correct format and characters.
int	map_check(t_map *map)
{
	int	i;
	int	width;

	i = 0;
	if (map->map_file[i] == '\0' || map->map_file[i] < '0'
		|| map->map_file[i] > '9')
		return (error(2));
	while (map->map_file[i] >= '0' && map->map_file[i] <= '9')
		i++;
	if (map->map_file[i] < '0' || map->map_file[i] > '9')
		map->height = ft_atoi(map->map_file);
	else
		return (error(2));
	if (!map_check_characters(map, i))
		return (0);
	i += 4;
	width = 0;
	while (map->map_file[i + width] != '\n' && map->map_file[i + width] != '\0')
		width++;
	map->width = width;
	if (!lines_check(map, i, 0, 0))
		return (0);
	return (1);
}
