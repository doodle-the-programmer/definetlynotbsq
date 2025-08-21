/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgomes-b <dgomes-b@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 11:41:43 by dgomes-b          #+#    #+#             */
/*   Updated: 2025/08/19 12:32:41 by dgomes-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
# define MAIN_H

# define X 1
# define Y 0

// write()
# include <unistd.h>
// malloc(), free(), open(), read(), close() and exit()
# include <stdlib.h>
// O_RDONLY
# include <fcntl.h>

// obstacle_locations = {Null, {0, 1, 0, 0}}
typedef struct s_map
{
	int		**obstacle_locations;
	char	*map_file;
	int		height;
	int		width;
	char	empty;
	char	obstacle;
	char	full;
}			t_map;

// x and y coordinates for start and end, whether or not
// it has an obstacle in it and the total size
typedef struct s_square
{
	int		start_x;
	int		start_y;
	int		end_x;
	int		end_y;
}			t_square;

// utils.c
int			error(int error_code);
int			ft_atoi(char *str);
char		*ft_strncpy(char *dest, char *src, unsigned int n);
void		free_map(t_map *map);

// map_check.c
int			map_check(t_map *map);

// map_import.c
int			import_map(char *map_path, t_map *map);

// map_populate.c
void		populate_map(t_map *map);

// find_square.c
t_square	init_square(int start_coords[2]);
void		find_square(t_map *map, t_square *result_square);

// takes a map array, fills the square inside it,
// and prints it (handles the map_array free itself)
void		print_map(char **map_array, t_map map, t_square square);

// returns a map array,that will be used in the function above:
// print_map. freeing will be done by print_map.
char		**parse_map(t_map map);

#endif
