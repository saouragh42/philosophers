/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 23:16:04 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/19 15:52:36 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_data
{
	int				nb_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat_count;
	long			start_time;
	int				died_or_satiated;
	pthread_mutex_t	*forks;
	pthread_mutex_t	mic_mutex;
	pthread_mutex_t	simulation_mutex;
	pthread_mutex_t	meal_mutex;
}	t_data;

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	long			last_meal_time;
	int				meals_eaten;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}	t_philo;

int		parse_arguments(int argc, char **argv);
int		ft_atoi(const char *str);
int		init_data(t_data *data, int argc, char **argv);
int		init_philos(t_philo **philos, t_data *data);
void	cleanup_data(t_data *data, t_philo *philos);
long	get_time_ms(void);
void	ft_usleep(long duration_ms);
void	speak_your_mind(t_philo *philo, char *action);
void	take_forks(t_philo *philo);
void	release_forks(t_philo *philo);
void	philo_eat(t_philo *philo);
void	philo_sleep(t_philo *philo);
void	philo_think(t_philo *philo);
void	*philosopher_routine(void *arg);
void	*death_angel(void *arg);
int		is_simulation_over(t_data *data);

#endif
