/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbelleuv <hbelleuv@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 18:17:02 by hbelleuv          #+#    #+#             */
/*   Updated: 2026/04/26 08:05:13 by hbelleuv         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	now_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
		return (0);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	ft_sleep(long time_ms, t_data *data)
{
	long	start;

	start = now_ms();
	while (now_ms() - start < time_ms)
	{
		if (get_stop(data))
			break ;
		usleep(100);
	}
}

int	get_stop(t_data *data)
{
	int	stop;

	pthread_mutex_lock(&data->state_mutex);
	stop = data->stop;
	pthread_mutex_unlock(&data->state_mutex);
	return (stop);
}

void	set_stop(t_data *data, int value)
{
	pthread_mutex_lock(&data->state_mutex);
	data->stop = value;
	pthread_mutex_unlock(&data->state_mutex);
}
