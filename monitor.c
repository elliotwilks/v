/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elwilks <elwilks@student.42bangkok.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 17:25:09 by elwilks           #+#    #+#             */
/*   Updated: 2026/08/24 17:24:48 by elwilks          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_meals(t_config *config)
{
	int	i;
	int	done_count;

	if (config->must_eat_count <= 0)
		return (0);
	done_count = 0;
	i = 0;
	while (i < config->number_of_philosophers)
	{
		if (config->philos[i].meals_eaten >= config->must_eat_count)
			done_count++;
		i++;
	}
	if (done_count == config->number_of_philosophers)
		return (1);

	return (0);
}

int	check_if_dead(t_config *config)
{
	long	since_last_meal;
	int		i;

	i = 0;
	while (i < config->number_of_philosophers)
	{
		pthread_mutex_lock(&config->dead_lock);
		since_last_meal = get_time_ms() - config->philos[i].last_meal_time;
		if (since_last_meal >= config->time_to_die)
		{
			config->dead = 1;
			pthread_mutex_unlock(&config->dead_lock);
			printf("%ld %d died\n",
				get_time_ms() - config->start_time, config->philos[i].id);
			return (1);
		}
		pthread_mutex_unlock(&config->dead_lock);
		i++;
	}
	return (0);
}

int	monitor(t_config *config)
{
	while (1)
	{
		if (check_if_dead(config) == 1)
			return (1);
		if (check_meals(config) == 1)
		{
			pthread_mutex_lock(&config->dead_lock);
			config->dead = 1;
			pthread_mutex_unlock(&config->dead_lock);
			return (1);
		}
		usleep(1000);
	}
}
