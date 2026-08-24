/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   r.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elwilks <elwilks@student.42bangkok.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 17:25:23 by elwilks           #+#    #+#             */
/*   Updated: 2026/08/20 17:25:25 by elwilks          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// Forward Decleration
static int	is_dead(t_config *config);
void		precise_sleep(long ms, t_config *config);

static int	take_forks(t_philo *philo)
{
	pthread_mutex_t	*first;
	pthread_mutex_t	*second;

	if (fork_assign(&first, &second, philo) == 1)
		return (1);
	pthread_mutex_lock(first);
	if (is_dead(philo->config))
	{
		pthread_mutex_unlock(first);
		return (1);
	}
	printf("%ld %d has taken a fork\n",
		get_time_ms() - philo->config->start_time, philo->id);
	pthread_mutex_lock(second);
	if (is_dead(philo->config))
	{
		pthread_mutex_unlock(first);
		pthread_mutex_unlock(second);
		return (1);
	}
	printf("%ld %d has taken a fork\n",
		get_time_ms() - philo->config->start_time, philo->id);
	return (0);
}

static void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->config->dead_lock);
	philo->last_meal_time = get_time_ms();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->config->dead_lock);
	printf("%ld %d is eating\n",
		get_time_ms() - philo->config->start_time, philo->id);
	usleep(philo->config->time_to_eat * 1000);
}

static void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

static int	is_dead(t_config *config)
{
	int	result;

	pthread_mutex_lock(&config->dead_lock);
	result = config->dead;
	pthread_mutex_unlock(&config->dead_lock);
	return (result);
}

void	*r(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (!is_dead(philo->config))
	{
		if (take_forks(philo))
			break ;
		eat(philo);
		release_forks(philo);
		if (is_dead(philo->config))
			break ;
		printf("%ld %d is sleeping\n",
			get_time_ms() - philo->config->start_time, philo->id);
		usleep(philo->config->time_to_sleep * 1000);
		if (is_dead(philo->config))
			break ;
		printf("%ld %d is thinking\n",
			get_time_ms() - philo->config->start_time, philo->id);
	}
	return (NULL);
}
