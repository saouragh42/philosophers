/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: saouragh <saouragh@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 23:15:24 by saouragh          #+#    #+#             */
/*   Updated: 2025/12/20 17:12:42 by saouragh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/philo.h"

static int	create_philosophers(t_data *data, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < data->nb_philos)
	{
		if (pthread_create(&philos[i].thread, NULL,
				philosopher_routine, &philos[i]) != 0)
		{
			printf("Error: Thread creation failed\n");
			return (0);
		}
		i++;
	}
	return (1);
}

static int	start_simulation(t_data *data, t_philo *philos)
{
	pthread_t	angel;
	int			i;

	if (!create_philosophers(data, philos))
		return (0);
	if (pthread_create(&angel, NULL, death_angel, philos) != 0)
	{
		printf("Error: Death Angel thread creation failed\n");
		return (0);
	}
	pthread_join(angel, NULL);
	i = 0;
	while (i < data->nb_philos)
	{
		pthread_join(philos[i].thread, NULL);
		i++;
	}
	return (1);
}

int	main(int argc, char **argv)
{
	t_data	data;
	t_philo	*philos;

	if (!parse_arguments(argc, argv))
		return (1);
	if (!init_data(&data, argc, argv))
		return (1);
	if (!init_philos(&philos, &data))
	{
		cleanup_data(&data, NULL);
		return (1);
	}
	if (!start_simulation(&data, philos))
	{
		cleanup_data(&data, philos);
		return (1);
	}
	cleanup_data(&data, philos);
	return (0);
}
