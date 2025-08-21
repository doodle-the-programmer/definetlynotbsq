/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_import.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgomes-b <dgomes-b@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 10:48:52 by dgomes-b          #+#    #+#             */
/*   Updated: 2025/08/19 10:32:51 by dgomes-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

// Copy the content of the given file to a string in memory.
static void	copy_to_memory(char *map_path, char *map_file, int fd)
{
	char	buffer[4100];
	int		bytes_read;
	int		map_file_i;
	int		src_i;

	fd = open(map_path, O_RDONLY);
	if (fd == -1)
	{
		free(map_file);
		error(1);
	}
	map_file_i = 0;
	bytes_read = read(fd, buffer, 4100);
	while (bytes_read > 0)
	{
		src_i = 0;
		while (src_i < bytes_read)
		{
			map_file[map_file_i] = buffer[src_i];
			map_file_i++;
			src_i++;
		}
		bytes_read = read(fd, buffer, 4100);
	}
	close(fd);
}

// Given an opened file, calculate its size, allocate memory for a copy of
// its content and trigger the copy of that content to memory.
static char	*map_to_memory(int fd, char *map_path)
{
	char	buffer[4100];
	int		bytes_read;
	int		size;
	char	*map_file;

	size = 0;
	bytes_read = read(fd, buffer, 4100);
	while (bytes_read > 0)
	{
		size += bytes_read;
		bytes_read = read(fd, buffer, 4100);
	}
	close(fd);
	if (size < 7)
	{
		error(2);
		return ("");
	}
	map_file = malloc(sizeof(char) * (size + 1));
	if (map_file == NULL)
		error(1);
	map_file[size] = '\0';
	copy_to_memory(map_path, map_file, fd);
	return (map_file);
}

// From a given map file, check if the file exists/can be opened, make a
// copy to memory and, if it has the correct format and characters,
// populate the t_map struct with the correct values.
int	import_map(char *map_path, t_map *map)
{
	int	fd;

	fd = open(map_path, O_RDONLY);
	if (fd == -1)
		return (error(2));
	map->map_file = map_to_memory(fd, map_path);
	if (map->map_file[0] == '\0')
	{
		return (0);
	}
	if (!map_check(map))
	{
		return (0);
	}
	map->obstacle_locations = malloc(sizeof(int *) * (map->height + 1));
	if (map->obstacle_locations == NULL)
		error(1);
	map->obstacle_locations[map->height] = NULL;
	populate_map(map);
	return (1);
}
