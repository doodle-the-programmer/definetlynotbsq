/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgomes-b <dgomes-b@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 11:00:13 by dgomes-b          #+#    #+#             */
/*   Updated: 2025/08/19 12:36:08 by dgomes-b         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

// Prints the given error code message to the stderr and exits the
// program with the correct status code.
int	error(int error_code)
{
	if (error_code == 1)
	{
		write(2, "error\n", 6);
		exit(1);
	}
	else if (error_code == 2)
	{
		write(2, "map error\n", 10);
		return (0);
	}
	exit(-1);
}

// Convert a number in a string and return an integer.
int	ft_atoi(char *str)
{
	int	i;
	int	sign;
	int	result;

	i = 0;
	sign = 1;
	result = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	while (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign *= -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		result = (result * 10) + (str[i] - '0');
		i++;
	}
	return (result * sign);
}

// Copies an n amount of bytes from src to dest.
char	*ft_strncpy(char *dest, char *src, unsigned int n)
{
	unsigned int	i;

	i = 0;
	while (i < n && src[i] != '\0')
	{
		dest[i] = src[i];
		i++;
	}
	while (i < n)
	{
		dest[i] = '\0';
		i++;
	}
	return (dest);
}

// Free all memory allocated for map information.
void	free_map(t_map *map)
{
	int	i;

	free(map->map_file);
	i = 0;
	while (i < map->height)
		free(map->obstacle_locations[i++]);
	free(map->obstacle_locations);
}
