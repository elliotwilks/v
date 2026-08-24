/*
::::::::::::::::::::::::::::::   NOTES   :::::::::::::::::::::::::::::::

Parsing the arguments. If there is 6 arguments

Argument 5 is the Number of times each philosopher must eat

This argument is optional.

So if the philosphers have eat the same amount of times of the number of
times they must eat then the program will stop.

This variable is tracked in the program. However it is first setup in the
parse args function with the following code.

If argument count is 6 then in the config the must eat count is set to
args[4].

Argument count


./a.out 	5			800			   200 			200			10
	1		2		 	 3       		4			 5		    6
  name    No. Philo   time_td		 time_te		time_ts		amount_to_eat
argv[0]   argv[1]    argv[2]        argv[3]        argv[4]       argv[5]

the args array variable removes the ./a.out so args looks like

		   args[0]   args[1]         args[2]         args[3]      args[4]

So this is stored in te must_eat_count.

This variable is monitored by the monitor function. Inside the monitor
function there is the check_meals() function.

This function returns what?


static int	check_meals(t_config *config)
{
	int	i;
	int	done_count;

	// If the must eat count is set to -1 then that means
	// This was not passed as an arguemnt return 0
	if (config->must_eat_count <= 0)
		return (0);

	// setting the values
	done_count = 0;
	i = 0;

	// Go through the number of philosphers
	while (i < config->number_of_philosophers)
	{
		// If the number of meals the philosopher has eat is larger
		// or equal to the must eat count then increase the done_count
		if (config->philos[i].meals_eaten >= config->must_eat_count)
			done_count++;
		i++;
	}
	// If the none count is equal to the numner of philosphers
	// That means all the phiosphers have eaten all of the meals
	// they need to eat. This clever
	return (done_count == config->number_of_philosophers);
}

*/
/*
Lets look through the check if dead function
*/
/*
int	check_if_dead(t_config *config)
{
	long	since_last_meal;
	int		i;

	// Loop through all the philopers
	i = 0;
	while (i < config->number_of_philosophers)
	{
		// Lock the deadlock mutex
		pthread_mutex_lock(&config->dead_lock);

		since_last_meal = get_time_ms() - config->philos[i].last_meal_time;
		// Gets time since last meal

		// If the time since he last ate is more than the time he
		// has till he dies then set the dead varaible to 1 and
		// Unlock the mutex an reaturn 1
		if (since_last_meal >= config->time_to_die)
		{
			config->dead = 1;
			pthread_mutex_unlock(&config->dead_lock);
			printf("%ld %d died\n",
				get_time_ms() - config->start_time, config->philos[i].id);
			return (1);
		}
		// if not then just unlock the mutex and move onto the next philo
		pthread_mutex_unlock(&config->dead_lock);
		i++;
	}
	// Return 0 if no philosophers are dead
	return (0);
}

I need to make some adjustments to my functions

I need to create a print mutex so that each threads prints the message
at one time and dont overlap each other. I also need to adjust the routine
function so that it uses the odd and even method

if (philosopher_id % 2 == 0) <--- this selects the philosphers with even
number ideas and makes them sleep so that the other philospohers grab the
forks first.

I also need to make a custom ft_usleep function to make sure I get the
correct time. 

*/
