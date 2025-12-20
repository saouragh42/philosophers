/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 00:45:00 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/20 17:13:23 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

static int	has_eaten_enough(t_philo *philo)
{
	int	done;

	if (philo->data->must_eat_count == -1)
		return (0);
	pthread_mutex_lock(&philo->data->meal_mutex);
	done = (philo->meals_eaten >= philo->data->must_eat_count);
	pthread_mutex_unlock(&philo->data->meal_mutex);
	return (done);
}

static void	philo_sleep(t_philo *philo)
{
	speak_your_mind(philo, "is sleeping");
	ft_usleep(philo->data->time_to_sleep);
}

static void	philo_think(t_philo *philo)
{
	speak_your_mind(philo, "is thinking");
}

void	*philosopher_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->nb_philos == 1)
	{
		speak_your_mind(philo, "has taken a fork");
		ft_usleep(philo->data->time_to_die + 1);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		ft_usleep(10);
	while (!is_simulation_over(philo->data))
	{
		philo_eat(philo);
		if (is_simulation_over(philo->data) || has_eaten_enough(philo))
			break ;
		philo_sleep(philo);
		if (is_simulation_over(philo->data))
			break ;
		philo_think(philo);
	}
	return (NULL);
}
