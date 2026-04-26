/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbelleuv <hbelleuv@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/05 12:21:04 by hbelleuv          #+#    #+#             */
/*   Updated: 2026/03/25 22:17:50 by hbelleuv         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	is_positive_nb(char *str)
{
	int	i;

	if (!str || !str[0])
		return (0);
	i = 0;
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

int	ft_atol(char *str, long *result)
{
	long	res;
	int		i;

	if (!is_positive_nb(str))
		return (0);
	i = 0;
	res = 0;
	while (str[i])
	{
		if (res > (LONG_MAX - (str[i] - '0')) / 10)
			return (0);
		res = res * 10 + (str[i] - '0');
		i++;
	}
	*result = res;
	return (1);
}

int	parse_args(int argc, char **argv, t_data *data)
{
	long	value;

	if (argc != 5 && argc != 6)
		return (0);
	if (!ft_atol(argv[1], &value) || value <= 0 || value > INT_MAX)
		return (0);
	data->nb_philo = (int)value;
	if (!ft_atol(argv[2], &value) || value <= 0)
		return (0);
	data->time_to_die = value;
	if (!ft_atol(argv[3], &value) || value <= 0)
		return (0);
	data->time_to_eat = value;
	if (!ft_atol(argv[4], &value) || value <= 0)
		return (0);
	data->time_to_sleep = value;
	data->must_eat = -1;
	if (argc == 6)
	{
		if (!ft_atol(argv[5], &value) || value <= 0 || value > INT_MAX)
			return (0);
		data->must_eat = (int)value;
	}
	return (1);
}
