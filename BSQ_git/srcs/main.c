/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpatrici <gpatrici@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 10:10:50 by dgomes-b          #+#    #+#             */
/*   Updated: 2025/08/19 17:18:20 by gpatrici         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void	process_file(char *map_path)
{
	t_map		map;
	char		**map_array;
	t_square	square;
	int			start_coords[2];

	start_coords[0] = 0;
	start_coords[1] = 0;
	if (!import_map(map_path, &map))
	{
		return ;
	}
	map_array = parse_map(map);
	square = init_square(start_coords);
	find_square(&map, &square);
	print_map(map_array, map, square);
	free_map(&map);
}

void	process_stdin(void)
{
	char	buffer[4101];
	int		bytes_read;

	bytes_read = read(0, buffer, 4100);
	buffer[bytes_read] = '\0';
	if (buffer[bytes_read - 1] == '\n')
		buffer[bytes_read - 1] = '\0';
	process_file(buffer);
}

int	main(int argc, char *argv[])
{
	int	i;

	if (argc == 1)
		process_stdin();
	else
	{
		i = 1;
		while (i < argc)
		{
			process_file(argv[i]);
			if (argc > 2 && i != argc - 1)
			{
				write(1, "\n", 1);
			}
			i++;
		}
	}
}
