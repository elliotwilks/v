/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elwilks <elwilks@student.42bangkok.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 17:24:59 by elwilks           #+#    #+#             */
/*   Updated: 2026/08/20 17:25:02 by elwilks          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	cleanup(t_config *config)
{
	int	i;

	if (config->forks)
	{
		i = 0;
		while (i < config->number_of_philosophers)
		{
			pthread_mutex_destroy(&config->forks[i]);
			i++;
		}
		free(config->forks);
	}
	pthread_mutex_destroy(&config->dead_lock);
	if (config->threads)
		free(config->threads);
	if (config->philos)
		free(config->philos);
}

int	init_config(t_config *config)
{
	int	i;

	config->forks = malloc(sizeof(pthread_mutex_t)
			* config->number_of_philosophers);
	if (!config->forks)
		return (printf("Error: Malloc Failed\n"), 0);
	config->threads = malloc(sizeof(pthread_t)
			* config->number_of_philosophers);
	if (!config->threads)
		return (printf("Error: Malloc Failed\n"), 0);
	i = 0;
	while (i < config->number_of_philosophers)
	{
		if (pthread_mutex_init(&config->forks[i], NULL) != 0)
			return (printf("Error: Mutex Init Failed\n"), 0);
		i++;
	}
	if (pthread_mutex_init(&config->dead_lock, NULL) != 0)
		return (printf("Error: Mutex Init Failed\n"), 0);
	config->dead = 0;
	config->start_time = get_time_ms();
	return (1);
}

int	init_philos(t_config *config)
{
	int	i;
	int	no_of_philos;

	no_of_philos = config->number_of_philosophers;
	config->philos = malloc(sizeof(t_philo) * no_of_philos);
	if (config->philos == NULL)
		return (printf("Error: Malloc Failed\n"), 0);
	i = 0;
	while (i < no_of_philos)
	{
		config->philos[i].id = i + 1;
		config->philos[i].meals_eaten = 0;
		config->philos[i].last_meal_time = config->start_time;
		config->philos[i].config = config;
		config->philos[i].left_fork = &config->forks[i];
		config->philos[i].right_fork = &config->forks[(i + 1) % no_of_philos];
		i++;
	}
	return (1);
}
