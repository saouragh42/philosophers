/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 17:02:34 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/20 17:10:38 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

int	is_simulation_over(t_data *data)
{
	int	over;

	pthread_mutex_lock(&data->simulation_mutex);
	over = data->died_or_satiated;
	pthread_mutex_unlock(&data->simulation_mutex);
	return (over);
}

static int	check_philosopher_death(t_philo *philo)
{
	long	time_since_meal;

	pthread_mutex_lock(&philo->data->meal_mutex);
	if (philo->data->must_eat_count != -1
		&& philo->meals_eaten >= philo->data->must_eat_count)
	{
		pthread_mutex_unlock(&philo->data->meal_mutex);
		return (0);
	}
	time_since_meal = get_time_ms() - philo->last_meal_time;
	pthread_mutex_unlock(&philo->data->meal_mutex);
	if (time_since_meal > philo->data->time_to_die)
	{
		pthread_mutex_lock(&philo->data->simulation_mutex);
		philo->data->died_or_satiated = 1;
		pthread_mutex_unlock(&philo->data->simulation_mutex);
		pthread_mutex_lock(&philo->data->mic_mutex);
		printf("%ld %d died\n", get_time_ms() - philo->data->start_time,
			philo->id);
		pthread_mutex_unlock(&philo->data->mic_mutex);
		return (1);
	}
	return (0);
}

static int	check_all_ate_enough(t_philo *philos, t_data *data)
{
	int	i;
	int	all_done;

	if (data->must_eat_count == -1)
		return (0);
	all_done = 1;
	i = 0;
	pthread_mutex_lock(&data->meal_mutex);
	while (i < data->nb_philos)
	{
		if (philos[i].meals_eaten < data->must_eat_count)
		{
			all_done = 0;
			break ;
		}
		i++;
	}
	if (all_done)
	{
		pthread_mutex_lock(&data->simulation_mutex);
		data->died_or_satiated = 1;
		pthread_mutex_unlock(&data->simulation_mutex);
	}
	pthread_mutex_unlock(&data->meal_mutex);
	return (all_done);
}

void	*death_angel(void *arg)
{
	t_philo	*philos;
	int		i;

	philos = (t_philo *)arg;
	while (!is_simulation_over(philos[0].data))
	{
		i = 0;
		while (i < philos[0].data->nb_philos)
		{
			if (check_philosopher_death(&philos[i]))
				return (NULL);
			i++;
		}
		if (check_all_ate_enough(philos, philos[0].data))
			return (NULL);
		usleep(1000);
	}
	return (NULL);
}
