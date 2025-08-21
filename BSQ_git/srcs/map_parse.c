/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parse.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpatrici <gpatrici@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 16:53:04 by gpatrici          #+#    #+#             */
/*   Updated: 2025/08/19 12:21:50 by gpatrici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

// Parse the map into an easier to use (and change)
// array of lines for the final print
// result = {{.......o..\0},{...o......\0}} (NO NULL TERMINATOR
// USE map.height!)
char	**parse_map(t_map map)
{
	char	**result;
	int		line;
	int		map_char;
	int		result_char;

	result = malloc(sizeof(char *) * map.height);
	if (result == NULL)
		error(1);
	map_char = 0;
	line = 0;
	while (map.map_file[map_char] != '\n')
		map_char++;
	map_char++;
	while (line < map.height)
	{
		result_char = 0;
		result[line] = malloc(sizeof(char) * (map.width + 1));
		while (map.map_file[map_char] != '\n' && map.map_file[map_char] != '\0')
			result[line][result_char++] = map.map_file[map_char++];
		result[line][result_char] = '\0';
		if (map.map_file[map_char] == '\n')
			map_char++;
		line++;
	}
	return (result);
}

// Changes map array to insert FULL char in every slot the square occupies
static void	get_square_map(char **map_array, t_map map, t_square square)
{
	int	x;
	int	y;

	y = square.start_y;
	while (y <= square.end_y)
	{
		x = square.start_x;
		while (x <= square.end_x)
		{
			map_array[y][x] = map.full;
			x++;
		}
		y++;
	}
}

// Prints map after changing the map array (that was passed in)
// And frees array as it prints through it (CANT USE ARRAY AGAIN)
void	print_map(char **map_array, t_map map, t_square square)
{
	int	line;

	get_square_map(map_array, map, square);
	line = 0;
	while (line < map.height)
	{
		write(1, map_array[line], map.width);
		write(1, "\n", 1);
		free(map_array[line]);
		line++;
	}
	free(map_array);
}
