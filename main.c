/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elwilks <elwilks@student.42bangkok.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 17:25:04 by elwilks           #+#    #+#             */
/*   Updated: 2026/08/20 21:10:57 by elwilks          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	int			i;
	t_config	config;

	if (parse_args(argc, argv, &config) == 0)
		return (1);
	if (init_config(&config) == 0)
		return (cleanup(&config), 1);
	if (init_philos(&config) == 0)
		return (cleanup(&config), 1);
	i = 0;
	while (i < config.number_of_philosophers)
	{
		if (pthread_create(&config.threads[i], NULL, r, &config.philos[i]) != 0)
			return (printf("Error: Thread Create Failed\n"), 1);
		i++;
	}
	monitor(&config);

	i = 0;
	while (i < config.number_of_philosophers)
	{
		if (pthread_join(config.threads[i], NULL) != 0)
			return (printf("Error: Thread Join Failed\n"), 1);
		i++;
	}
	return (cleanup(&config), 0);
}
