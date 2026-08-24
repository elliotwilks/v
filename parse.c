/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elwilks <elwilks@student.42bangkok.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 17:25:14 by elwilks           #+#    #+#             */
/*   Updated: 2026/08/20 20:45:15 by elwilks          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*Checks if each value is a number between 0 and 9*/
static int	is_positive_number(char *str)
{
	int	i;

	if (str == NULL || !*str)
		return (0);
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

/*Convets each string of numbers to long. Returns -1 on error*/
static long	atoi_positive(char *str)
{
	long	nbr;
	int		i;
	int		digit;

	nbr = 0;
	i = 0;
	while (str[i])
	{
		digit = str[i] - '0';
		if (nbr > (LONG_MAX - digit) / 10)
			return (-1);
		nbr = nbr * 10 + digit;
		i++;
	}
	return (nbr);
}

void	fill_config(int *args, t_config *config)
{
	config->number_of_philosophers = (int)args[0];
	config->time_to_die = args[1];
	config->time_to_eat = args[2];
	config->time_to_sleep = args[3];
	config->must_eat_count = 0;
}

/*Parses all the argv arguments into the config*/
int	parse_args(int argc, char **argv, t_config *config)
{
	int		i;
	int		args[5];

	if (argc != 5 && argc != 6)
		return (printf("Incorrect Number of Arguments\n"), 0);
	i = 1;
	while (i < argc)
	{
		if (is_positive_number(argv[i]) == 0)
			return (printf("Only Positive Numbers\n"), 0);
		args[i - 1] = atoi_positive(argv[i]);
		if (args[i - 1] < 0)
			return (printf("Error: Number Too Big\n"), 0);
		i++;
	}
	if (args[0] < 1 || args[0] > 200)
		return (printf("Error: No of Philo must be between 1 and 200\n"), 0);
	fill_config(args, config);
	if (argc == 6)
		config->must_eat_count = args[4];
	else
		config->must_eat_count = -1;
	return (1);
}
