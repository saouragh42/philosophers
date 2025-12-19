/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 23:45:00 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/19 20:40:54 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

static int	init_mutexes(t_data *data)
{
	if (pthread_mutex_init(&data->mic_mutex, NULL) != 0)
	{
		printf("Error: Mic mutex initialization failed\n");
		return (0);
	}
	if (pthread_mutex_init(&data->simulation_mutex, NULL) != 0)
	{
		printf("Error: Simulation mutex initialization failed\n");
		return (0);
	}
	if (pthread_mutex_init(&data->meal_mutex, NULL) != 0)
	{
		printf("Error: Meal mutex initialization failed\n");
		return (0);
	}
	return (1);
}

static int	init_forks(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->nb_philos);
	if (!data->forks)
	{
		printf("Error: Memory allocation failed\n");
		return (0);
	}
	i = 0;
	while (i < data->nb_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			printf("Error: Mutex initialization failed\n");
			return (0);
		}
		i++;
	}
	return (1);
}

int	init_data(t_data *data, int argc, char **argv)
{
	data->nb_philos = ft_atoi(argv[1]);
	data->time_to_die = ft_atoi(argv[2]);
	data->time_to_eat = ft_atoi(argv[3]);
	data->time_to_sleep = ft_atoi(argv[4]);
	if (argc == 6)
		data->must_eat_count = ft_atoi(argv[5]);
	else
		data->must_eat_count = -1;
	data->start_time = get_time_ms();
	data->died_or_satiated = 0;
	if (!init_mutexes(data))
		return (0);
	if (!init_forks(data))
		return (0);
	return (1);
}

int	init_philos(t_philo **philos, t_data *data)
{
	int	i;

	*philos = malloc(sizeof(t_philo) * data->nb_philos);
	if (!*philos)
	{
		printf("Error: Memory allocation failed\n");
		return (0);
	}
	i = 0;
	while (i < data->nb_philos)
	{
		(*philos)[i].id = i + 1;
		(*philos)[i].last_meal_time = data->start_time;
		(*philos)[i].meals_eaten = 0;
		(*philos)[i].data = data;
		(*philos)[i].left_fork = &data->forks[i];
		(*philos)[i].right_fork = &data->forks[(i + 1) % data->nb_philos];
		i++;
	}
	return (1);
}

void	cleanup_data(t_data *data, t_philo *philos)
{
	int	i;

	pthread_mutex_destroy(&data->mic_mutex);
	pthread_mutex_destroy(&data->simulation_mutex);
	pthread_mutex_destroy(&data->meal_mutex);
	if (data->forks)
	{
		i = 0;
		while (i < data->nb_philos)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
	}
	if (philos)
		free(philos);
}
