/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elwilks <elwilks@student.42bangkok.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/20 17:25:18 by elwilks           #+#    #+#             */
/*   Updated: 2026/08/20 19:20:35 by elwilks          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

/*::::::::::::::::::::   LIBRARIES   :::::::::::::::::::::*/

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <pthread.h>
# include <limits.h>

/*::::::::::::::::::::   STRUCTS    :::::::::::::::::::::*/

// Forward Decleration
typedef struct s_config	t_config;

typedef struct s_philo
{
	int				id;
	long			last_meal_time;
	int				meals_eaten;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_config		*config;
}	t_philo;

typedef struct s_config
{
	int				number_of_philosophers;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat_count;
	long			start_time;
	int				dead;
	pthread_mutex_t	dead_lock;
	pthread_mutex_t	*forks;
	pthread_t		*threads;
	t_philo			*philos;
}	t_config;

/*::::::::::::::::::::   FUNCTIONS    :::::::::::::::::::::*/

int		init_config(t_config *config);
int		init_philos(t_config *config);
int		parse_args(int argc, char **argv, t_config *config);
void	*r(void *arg);
long	get_time_ms(void);
int		monitor(t_config *config);
void	cleanup(t_config *config);
int		fork_assign(pthread_mutex_t **f, pthread_mutex_t **s, t_philo *philo);

#endif //PHILO_H
