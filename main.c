/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbelleuv <hbelleuv@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 22:18:27 by hbelleuv          #+#    #+#             */
/*   Updated: 2026/03/26 10:50:53 by hbelleuv         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_data		data;
	pthread_t	monitor;

	if (!parse_args(argc, argv, &data))
		return (write(2, "Error\n", 6), 1);
	if (!init_data(&data))
		return (write(2, "Error\n", 6), 1);
	if (!init_forks(&data))
		return (cleanup_data(&data), write(2, "Error\n", 6), 1);
	if (!init_philos(&data))
		return (cleanup_data(&data), write(2, "Error\n", 6), 1);
	data.start_time = now_ms();
	if (!create_threads(&data))
		return (cleanup_data(&data), write(2, "Error\n", 6), 1);
	if (pthread_create(&monitor, NULL, monitor_routine, &data) != 0)
	{
		set_stop(&data, 1);
		join_threads(&data);
		return (cleanup_data(&data), write(2, "Error\n", 6), 1);
	}
	pthread_join(monitor, NULL);
	join_threads(&data);
	cleanup_data(&data);
	return (0);
}
