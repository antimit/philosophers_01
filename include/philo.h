#ifndef PHILO_H
# define PHILO_H

/* ============================= */
/*            INCLUDES           */
/* ============================= */
# include <unistd.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <stdint.h>
# include <stdbool.h>
#include <inttypes.h>

/* ============================= */
/*         CONSTANTS/MESSAGES    */
/* ============================= */
# define WRONG_INPUT  1
# define MALLOC_ERROR 2

# define TAKE_FORKS "has taken a fork"
# define THINK      "is thinking"
# define SLEEP      "is sleeping"
# define EAT        "is eating"
# define DIED       "died"

/* ============================= */
/*              TYPES            */
/* ============================= */
typedef enum e_philo_state
{
	EATING = 0,
	SLEEPING,
	THINKING,
	DEAD,
	FULL,
	IDLE
}	t_state;

struct s_data;

typedef struct s_philo
{
	int				id;
	int				nb_meals_had;
	struct s_data	*data;
	t_state			state;
	pthread_mutex_t	*left_f;
	pthread_mutex_t	*right_f;
	pthread_mutex_t	mut_state;
	pthread_mutex_t	mut_nb_meals_had;
	pthread_mutex_t	mut_last_eat_time;
	u_int64_t		last_eat_time;
}	t_philo;

typedef struct s_data
{
	int				nb_philos;
	int				nb_meals;
	int				nb_full_p;
	bool			keep_iterating;
	u_int64_t		eat_time;
	u_int64_t		die_time;
	u_int64_t		sleep_time;
	u_int64_t		start_time;
	pthread_mutex_t	mut_eat_t;
	pthread_mutex_t	mut_die_t;
	pthread_mutex_t	mut_sleep_t;
	pthread_mutex_t	mut_print;
	pthread_mutex_t	mut_nb_philos;
	pthread_mutex_t	mut_keep_iter;
	pthread_mutex_t	mut_start_time;
	pthread_t		monit_all_alive;
	pthread_t		monit_all_full;
	pthread_t		*philo_ths;
	pthread_mutex_t	*forks;
	t_philo			*philos;
}	t_data;

/* ============================= */
/*         ARG VALIDATION        */
/* ============================= */
int			validate_args(int argc, char **argv);
int			is_invalid_input(int argc, char **argv);
int			ft_atoi(char *str);
void		print_usage(void);

/* ============================= */
/*      ALLOCATION/INITIALIZE    */
/* ============================= */
int			allocate_data(t_data *data);
int			init_data(t_data *data, int argc, char **argv);
int			init_philos(t_data *data);
int			init_forks(t_data *data);

/* ============================= */
/*       THREAD MANAGEMENT       */
/* ============================= */
int			launch_threads(t_data *data);
int			join_threads(t_data *data);

/* ============================= */
/*          CORE ROUTINE         */
/* ============================= */
void		*philo_routine(void *philo_p);
bool		has_philo_died(t_philo *philo);

/* ============================= */
/*        MONITOR THREADS        */
/* ============================= */
void		*monitor_all_alive(void *data_p);
void		*monitor_all_full(void *data_p);

/* ============================= */
/*          FORK ACTIONS         */
/* ============================= */
int			acquire_forks(t_philo *philo);
int			acquire_right_fork(t_philo *philo);
int			acquire_left_fork(t_philo *philo);
void		release_right_fork(t_philo *philo);
void		release_left_fork(t_philo *philo);
void		release_forks(t_philo *philo);

/* ============================= */
/*          EAT ACTIONS          */
/* ============================= */
int			perform_eating(t_philo *philo);
void		update_last_meal_time(t_philo *philo);

/* ============================= */
/*     SLEEP/THINK ACTIONS       */
/* ============================= */
int			perform_sleep(t_philo *philo);
int			perform_thinking(t_philo *philo);

/* ============================= */
/*             TIME              */
/* ============================= */
u_int64_t	current_time_ms(void);
void		ft_usleep(uint64_t time);

/* ============================= */
/*            GETTERS            */
/* ============================= */
uint64_t	get_die_time(t_data *data);
uint64_t	get_eat_time(t_data *data);
uint64_t	get_sleep_time(t_data *data);
bool		get_keep_iter(t_data *data);
uint64_t	get_start_time(t_data *data);
int			get_nb_philos(t_data *data);
t_state		get_philo_state(t_philo *philo);
int			get_nb_meals_philo_had(t_philo *philo);
uint64_t	get_last_eat_time(t_philo *philo);

/* ============================= */
/*            SETTERS            */
/* ============================= */
void		update_keep_iter_flag(t_data *data, bool set_to);
void		update_philo_state(t_philo *philo, t_state state);

/* ============================= */
/*             UTILS             */
/* ============================= */
bool		has_meal_limit(t_data *data);
void		cleanup_data(t_data *data);
void		print_status(t_data *data, int id, char *msg);
int			handle_single_philo(t_philo *philo);

/* ============================= */
/*          ENTRY POINT          */
/* ============================= */
int			philosophers(int argc, char **argv);

#endif
