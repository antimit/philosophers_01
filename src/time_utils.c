

#include "philo.h"


void	ft_usleep(uint64_t sleep_time)
{
	u_int64_t	start;

	start = current_time_ms();
	while ((current_time_ms() - start) < sleep_time)
		usleep(500);
}

u_int64_t	current_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		return (0);
	return ((tv.tv_sec * (u_int64_t)1000) + (tv.tv_usec / 1000));
}


uint64_t	get_die_time(t_data *data)
{
	uint64_t	die_time;

	pthread_mutex_lock(&data->mut_die_t);
	die_time = data->die_time;
	pthread_mutex_unlock(&data->mut_die_t);
	return (die_time);
}