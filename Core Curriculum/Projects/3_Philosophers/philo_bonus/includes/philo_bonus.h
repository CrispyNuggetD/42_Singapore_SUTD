/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hnah <hnah@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/09 21:10:43 by hnah              #+#    #+#             */
/*   Updated: 2026/11/30 14:48:06 by hnah             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <errno.h>
# include <fcntl.h>
# include <limits.h>
# include <pthread.h>
# include <semaphore.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/stat.h>
# include <sys/time.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

/* From mandatory: input settings and millisecond polling interval. */
# define EAT_FOREVER -1
# define WAIT_CHECK_MICROSECONDS 100

# define SEM_FORKS_NAME "/hnah_philo_forks"
# define SEM_PAIR_NAME "/hnah_philo_take_pair"
# define SEM_PRINT_NAME "/hnah_philo_printing"
# define SEM_MEAL_NAME "/hnah_philo_meal_state"
# define SEM_STOP_CONFIRMATIONS_NAME "/hnah_philo_stop_confirmations"

/* Child exit codes are separate from the parent's function status enum. */
# define CHILD_DONE 0
# define CHILD_DIED 1
# define CHILD_ERROR 2

typedef enum e_status
{
	STATUS_OK,
	STATUS_STOPPED,
	STATUS_DONE,
	ERR_USAGE,
	ERR_NEGATIVE,
	ERR_INVALID_INTEGER,
	ERR_INTEGER_OVERFLOW,
	ERR_NON_POSITIVE,
	ERR_MALLOC,
	ERR_TIME,
	ERR_SLEEP,
	ERR_WRITE,
	ERR_FORK,
	ERR_WAITPID,
	ERR_KILL,
	ERR_NOT_IMPLEMENTED,
	ERR_INVALID_LOG_STATE,
	ERR_THREAD_CREATE,
	ERR_CHILD,
	ERR_SEM_OPEN,
	ERR_SEM_CLOSE,
	ERR_SEM_UNLINK,
	ERR_SEM_WAIT,
	ERR_SEM_POST,
	ERR_TOTAL
}	t_status;

typedef enum e_philo_state
{
	LOG_FORK,
	LOG_EATING,
	LOG_SLEEPING,
	LOG_THINKING,
	LOG_DIED,
	LOG_TOTAL
}	t_philo_state;

typedef struct s_config
{
	int		count;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	int		optional_meal_goal;
}	t_config;

typedef struct s_sim_bonus	t_sim_bonus;

/*
** The fields below describe one philosopher in its child process:
** id: philosopher number, from 1 to N.
** death_monitor_thread: watches this philosopher's starvation deadline.
** stop_listener_thread: waits for the parent's stop request.
** meal_state_lock: protects last_meal and meals_eaten.
** stop_request: the semaphore the parent posts to ask this child to stop.
** stop_lock: protects this child's stop_flag.
** last_meal: LAST meal START time, in milliseconds.
** meals_eaten: number of completed meals.
** sim: pointer to this child's copy of the simulation structure.
** Other processes do not see updates to these ordinary memory fields.
*/
typedef struct s_philo_bonus
{
	int				id;
	pthread_t		death_monitor_thread;
	pthread_t		stop_listener_thread;
	sem_t			*meal_state_lock;
	sem_t			*stop_request;
	sem_t			*stop_lock;
	long			last_meal;
	int				meals_eaten;
	int				stop_flag;
	t_sim_bonus		*sim;
}	t_philo_bonus;

/*
** Parent-owned bookkeeping. Children inherit copies, not shared updates.
** count is array capacity; alive_to_reap counts children not yet reaped.
** A positive PID identifies an unreaped child; zero means unused or reaped.
*/
typedef struct s_children
{
	pid_t	*pids;
	int		count;
	int		alive_to_reap;
}	t_children;

typedef struct s_sim_bonus
{
	t_config	config;
	t_children	children;
	long		start_time;
	sem_t		*forks_sem;
	sem_t		*take_pair_lock;
	sem_t		*printing_lock;
	sem_t		**all_stop_requests;
	sem_t		*stop_confirmations;
}	t_sim_bonus;

t_status	parse_input(int argc, char **argv, t_config *config);
t_status	ft_pos_atoi_status(const char *nptr, int *out_value);
t_status	write_guaranteed(int fd, const char *buffer, size_t length);
t_status	print_return_error(t_status status);
long		now_ms(void);
t_status	philo_wait_bonus(long duration_ms);
int			initial_wait_slots_bonus(t_philo_bonus *philo);
t_status	open_semaphore(sem_t **sem, const char *name, unsigned int value);
t_status	open_unique_semaphore(sem_t **sem, const char *prefix,
				unsigned int value);
t_status	init_bonus(t_sim_bonus *sim);
t_status	init_philo_bonus(t_philo_bonus *philo, t_sim_bonus *sim, int id);
t_status	start_bonus(t_sim_bonus *sim);
void		*monitor_philo_bonus(void *argument);
void		*listen_for_stop(void *argument);
t_status	supervise_children_bonus(t_sim_bonus *sim);
int			run_philo_bonus(t_sim_bonus *sim, int id);
t_status	cleanup_bonus(t_sim_bonus *sim, t_status status);
t_status	cleanup_philo_bonus(t_philo_bonus *philo, t_sim_bonus *sim);
t_status	init_children(t_children *children, int count);
t_status	fork_philo_bonus(t_children *children, int index, pid_t *pid);
t_status	wait_next_child(t_children *children, int *exit_code);
t_status	cleanup_children(t_children *children);
t_status	wait_semaphore(sem_t *sem);
t_status	release_forks_bonus(t_philo_bonus *philo, int count);
t_status	take_forks_bonus(t_philo_bonus *philo);
t_status	prepare_to_eat_bonus(t_philo_bonus *philo);
t_status	philo_eat_bonus(t_philo_bonus *philo);
t_status	log_philo_state_bonus(t_philo_bonus *philo, t_philo_state state);
long		thinking_wait_ms_bonus(t_philo_bonus *philo);
#endif
