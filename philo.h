/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hbelleuv <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 13:53:13 by hbelleuv          #+#    #+#             */
/*   Updated: 2026/03/26 14:01:21 by hbelleuv         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_data	t_data;
typedef struct s_philo	t_philo;

struct s_data
{
	int				nb_philo;
	int				must_eat;
	int				stop;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	long			start_time;
	t_philo			*philo;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	state_mutex;
};

struct s_philo
{
	int				id;
	int				meals_eaten;
	long			last_meal;
	t_data			*data;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
};

/* parsing */
int		parse_args(int argc, char **argv, t_data *data);

/* init */
int		init_data(t_data *data);
int		init_forks(t_data *data);
int		init_philos(t_data *data);

/* threads */
int		create_threads(t_data *data);
void	join_threads(t_data *data);

/* routine */
void	*routine(void *arg);
void	*monitor_routine(void *arg);

/* actions */
void	take_forks(t_philo *philo);
void	eat(t_philo *philo);
void	philo_sleep(t_philo *philo);
void	think(t_philo *philo);

/* utils */
long	now_ms(void);
void	ft_sleep(long time_ms, t_data *data);
void	print_status(t_philo *philo, char *msg);

/* state */
int		get_stop(t_data *data);
void	set_stop(t_data *data, int value);
int		philo_died(t_philo *philo, long now);
int		all_eat(t_data *data);

/* clean */
void	destroy_forks(t_data *data);
void	cleanup_data(t_data *data);

#endif
