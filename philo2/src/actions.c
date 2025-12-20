/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/19 00:30:01 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/20 21:48:06 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

void	take_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (philo->left_fork < philo->right_fork)
	{
		first = philo->left_fork;
		second = philo->right_fork;
	}
	else
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	pthread_mutex_lock(first);
	speak_your_mind(philo, "has taken a fork");
	pthread_mutex_lock(second);
	speak_your_mind(philo, "has taken a fork");
}

void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

static int	should_stop_eating(t_philo *philo)
{
	int	stop;

	pthread_mutex_lock(&philo->data->meal_mutex);
	stop = (philo->data->must_eat_count != -1
			&& philo->meals_eaten >= philo->data->must_eat_count);
	pthread_mutex_unlock(&philo->data->meal_mutex);
	return (stop);
}

static void	log_eating(t_philo *philo)
{
	long	timestamp;

	pthread_mutex_lock(&philo->data->mic_mutex);
	if (!is_simulation_over(philo->data))
	{
		timestamp = get_time_ms() - philo->data->start_time;
		printf("%ld %d is eating\n", timestamp, philo->id);
	}
	pthread_mutex_unlock(&philo->data->mic_mutex);
}

void	philo_eat(t_philo *philo)
{
	if (should_stop_eating(philo))
		return ;
	take_forks(philo);
	if (should_stop_eating(philo))
	{
		release_forks(philo);
		return ;
	}
	pthread_mutex_lock(&philo->data->meal_mutex);
	philo->last_meal_time = get_time_ms();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->meal_mutex);
	log_eating(philo);
	ft_usleep(philo->data->time_to_eat);
	release_forks(philo);
}
