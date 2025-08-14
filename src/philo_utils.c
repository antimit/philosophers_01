

#include "philo.h"

int	handle_single_philo(t_philo *philo)
{
	acquire_left_fork(philo);
	ft_usleep(get_die_time(philo->data));
	update_philo_state(philo, DEAD);
	return (1);
}

bool	has_meal_limit(t_data *data)
{
	if (data->nb_meals > 0)
		return (true);
	return (false);
}

void	cleanup_data(t_data *data)
{
	int	i;
	int	nb_philos;

	nb_philos = get_nb_philos(data);
	i = -1;
	while (++i < nb_philos)
	{
		pthread_mutex_destroy(&data->forks[i]);
		pthread_mutex_destroy(&data->philos[i].mut_state);
		pthread_mutex_destroy(&data->philos[i].mut_nb_meals_had);
		pthread_mutex_destroy(&data->philos[i].mut_last_eat_time);
	}
	pthread_mutex_destroy(&data->mut_die_t);
	pthread_mutex_destroy(&data->mut_eat_t);
	pthread_mutex_destroy(&data->mut_sleep_t);
	pthread_mutex_destroy(&data->mut_nb_philos);
	pthread_mutex_destroy(&data->mut_print);
	pthread_mutex_destroy(&data->mut_keep_iter);
	pthread_mutex_destroy(&data->mut_start_time);
	free(data->philo_ths);
	free(data->philos);
	free(data->forks);
}



void print_status(t_data *data, int id, char *msg)
{
    uint64_t time;

    time = current_time_ms() - get_start_time(data);
    pthread_mutex_lock(&data->mut_print);
    if (get_keep_iter(data) || strcmp(msg, DIED) == 0)
        printf("%" PRIu64 " %d %s\n", time, id, msg);
    pthread_mutex_unlock(&data->mut_print);
}


// void	print_mut(t_data *data, char *msg)
// {
// 	pthread_mutex_lock(&data->mut_print);
// 	printf("%s\n", msg);
// 	pthread_mutex_unlock(&data->mut_print);
// }
