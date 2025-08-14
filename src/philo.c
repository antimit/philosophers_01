#include "philo.h"







int	philosophers(int argc, char **argv)
{
	t_data	data;

	if (init_data(&data, argc, argv) != 0)
		return (MALLOC_ERROR);
	init_philos(&data);
	init_forks(&data);
	launch_threads(&data);
	join_threads(&data);
	cleanup_data(&data);
	return (0);
}