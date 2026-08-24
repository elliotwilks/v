/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elwilks <elwilks@student.42bangkok.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 19:14:22 by elwilks           #+#    #+#             */
/*   Updated: 2026/08/20 19:20:13 by elwilks          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	fork_assign(pthread_mutex_t **f, pthread_mutex_t **s, t_philo *philo)
{
	if (philo->config->number_of_philosophers == 1)
	{
		pthread_mutex_lock(philo->left_fork);
		printf("%ld %d has taken a fork\n",
			get_time_ms() - philo->config->start_time, philo->id);
		usleep(philo->config->time_to_sleep * 1000);
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	if (philo->left_fork < philo->right_fork)
	{
		*f = philo->left_fork;
		*s = philo->right_fork;
	}
	else
	{
		*f = philo->right_fork;
		*s = philo->left_fork;
	}
	return (0);
}
