

#include "philo.h"

void	update_keep_iter_flag(t_data *data, bool set_to)
{
	pthread_mutex_lock(&data->mut_keep_iter);
	data->keep_iterating = set_to;
	pthread_mutex_unlock(&data->mut_keep_iter);
}

void	update_philo_state(t_philo *philo, t_state state)
{
	pthread_mutex_lock(&philo->mut_state);
	if (philo->state != DEAD)
		philo->state = state;
	pthread_mutex_unlock(&philo->mut_state);
}


int	perform_sleep(t_philo *philo)
{
	update_philo_state(philo, SLEEPING);////
	if (get_philo_state(philo) == DEAD)////
		return (1);
	print_status(philo->data, philo->id, SLEEP);
	ft_usleep(get_sleep_time(philo->data));
	return (0);
}

int	perform_thinking(t_philo *philo)
{
	update_philo_state(philo, THINKING);
	if (get_philo_state(philo) == DEAD)
		return (1);
	print_status(philo->data, philo->id, THINK);
	return (0);
}
