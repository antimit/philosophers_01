#include "philo.h"

void	release_left_fork(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_f);
}

void	release_right_fork(t_philo *philo)
{
	pthread_mutex_unlock(philo->right_f);
}

void	release_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->left_f);
	pthread_mutex_unlock(philo->right_f);
}

int	acquire_left_fork(t_philo *philo)
{
	if (has_philo_died(philo) || get_philo_state(philo) == DEAD)
		return (1);
	pthread_mutex_lock(philo->left_f);
	print_status(philo->data, philo->id, TAKE_FORKS);
	return (0);
}

int	acquire_right_fork(t_philo *philo)
{
	if (has_philo_died(philo) || get_philo_state(philo) == DEAD)
		return (1);
	pthread_mutex_lock(philo->right_f);
	print_status(philo->data, philo->id, TAKE_FORKS);
	return (0);
}

int	acquire_forks(t_philo *philo)
{
	if (get_nb_philos(philo->data) == 1)
		return (handle_single_philo(philo));
	if (acquire_right_fork(philo) != 0)
		return (1);
	if (acquire_left_fork(philo) != 0)
	{
		release_right_fork(philo);
		return (1);
	}
	return (0);
}
