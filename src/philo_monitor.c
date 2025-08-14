
#include "philo.h"

bool	is_philo_full(t_data *data, t_philo *philo)
{
	bool	result;

	result = false;
	if (get_nb_meals_philo_had(philo) >= data->nb_meals)
		result = true;
	return (result);
}

bool	has_philo_died(t_philo *philo)
{
	bool		result;
	t_data		*data;

	data = philo->data;
	result = false;
	if (current_time_ms() - get_last_eat_time(philo) > get_die_time(data)
		&& get_philo_state(philo) != EATING)
	{
		update_philo_state(philo, DEAD);
		result = true;
	}
	return (result);
}

void	notify_all_philos(t_data *data)
{
	t_philo	*philos;
	int		i;
	int		nb_philos;

	nb_philos = get_nb_philos(data);
	philos = data->philos;
	i = -1;
	while (++i < nb_philos)
		update_philo_state(&philos[i], DEAD);
}

void	*monitor_all_full(void *data_p)
{
	t_data	*data;
	int		i;
	int		nb_philos;

	data = (t_data *)data_p;
	i = -1;
	nb_philos = get_nb_philos(data);
	while (++i < nb_philos && get_keep_iter(data))
	{
		
		if (is_philo_full(data, &data->philos[i]) == false)
			i = -1;
		usleep(1000);
	}
	if (get_keep_iter(data) == true)
	{
		update_keep_iter_flag(data, false);
		notify_all_philos(data);
	}
	return (NULL);
}
// usleep(200);

//  || (get_philo_state(&philos[i]) == DEAD
void	*monitor_all_alive(void *data_p)
{
	int		i;
	int		nb_philos;
	t_data	*data;
	t_philo	*philos;

	data = (t_data *)data_p;
	philos = data->philos;
	nb_philos = get_nb_philos(data);
	i = -1;
	while (++i < nb_philos && get_keep_iter(data))
	{
		if (has_philo_died(&philos[i]) && get_keep_iter(data))
		{
			print_status(data, philos[i].id, DIED);
			update_keep_iter_flag(data, false);
			notify_all_philos(data);
			break ;
		}
		if (i == nb_philos - 1)
			i = -1;
		usleep(1000);
	}
	return (NULL);
}
// usleep(200);
