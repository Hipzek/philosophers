/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbelleuv <hbelleuv@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 22:25:00 by hbelleuv          #+#    #+#             */
/*   Updated: 2026/04/26 08:12:02 by hbelleuv         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(500);
	if (philo->data->nb_philo == 1)
	{
		pthread_mutex_lock(philo->left_fork);
		print_status(philo, "has taken a fork");
		ft_sleep(philo->data->time_to_die, philo->data);
		pthread_mutex_unlock(philo->left_fork);
		return (NULL);
	}
	while (!get_stop(philo->data))
	{
		eat(philo);
		philo_sleep(philo);
		think(philo);
	}
	return (NULL);
}

static int	check_death(t_data *data)
{
	int		i;
	long	now;

	i = 0;
	while (i < data->nb_philo)
	{
		now = now_ms();
		if (philo_died(&data->philo[i], now))
		{
			set_stop(data, 1);
			pthread_mutex_lock(&data->print_mutex);
			printf("%ld %d died\n", now - data->start_time,
				data->philo[i].id);
			pthread_mutex_unlock(&data->print_mutex);
			return (1);
		}
		i++;
	}
	return (0);
}

void	*monitor_routine(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (!get_stop(data))
	{
		if (check_death(data))
			return (NULL);
		if (all_eat(data))
		{
			set_stop(data, 1);
			return (NULL);
		}
		usleep(100);
	}
	return (NULL);
}

int	philo_died(t_philo *philo, long now)
{
	long	last_meal;

	pthread_mutex_lock(&philo->data->state_mutex);
	last_meal = philo->last_meal;
	pthread_mutex_unlock(&philo->data->state_mutex);
	return (now - last_meal > philo->data->time_to_die);
}

int	all_eat(t_data *data)
{
	int	i;

	if (data->must_eat == -1)
		return (0);
	i = 0;
	pthread_mutex_lock(&data->state_mutex);
	while (i < data->nb_philo)
	{
		if (data->philo[i].meals_eaten < data->must_eat)
		{
			pthread_mutex_unlock(&data->state_mutex);
			return (0);
		}
		i++;
	}
	pthread_mutex_unlock(&data->state_mutex);
	return (1);
}
