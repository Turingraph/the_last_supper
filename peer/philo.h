/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptorsaku <ptorsaku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 21:09:56 by ptorsaku          #+#    #+#             */
/*   Updated: 2026/12/24 13:03:57 by ptorsaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h> //INT_MAX
# include <pthread.h> //pthread, mutex
# include <stdbool.h> // bool, true, false
# include <stdlib.h> //malloc, free
# include <unistd.h> // write, usleep()
# include <string.h> //memset()
# include <sys/time.h> // struct timeval

typedef struct s_table	t_table;

typedef struct s_philo
{
	t_table			*table;
	pthread_t		thread;
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;
	long long		lastmeal;
	int				meals_count;
	int				id;
}	t_philo;

struct	s_table
{
	t_philo			*philo_array;
	t_philo			*nearest_deathline;
	pthread_mutex_t	*fork_array;
	pthread_mutex_t	table_lock;
	long long		start;
	long long		die_us;
	long long		eat_us;
	long long		sleep_us;
	int				philo_count;
	int				eat_goal;
	int				remain_philo;
	int				forks_ready;
	int				threads_ready;
	bool			stop;
};

typedef enum e_status
{
	STATUS_OK = 0,
	STATUS_INVALID_ARGS,
	STATUS_SIZE_OVERFLOW,
	STATUS_ALLOC_FAILED,
	STATUS_MUTEX_FAILED,
	STATUS_THREAD_FAILED,
	STATUS_CLOCK_FAILED
}	t_status;

t_status	ft_init_table(t_table *table);
t_status	ft_start_workers(t_table *table);
void		ft_close_table(t_table *table);

void		*ft_worker(void *arg);

long long	ft_wait_start(t_table *table);
long long	ft_now_us(void);
bool		ft_wait_until(t_table *table, long long goal_time);
long long	ft_start_delay(t_philo *philo);

void		ft_print_locked_log(t_philo *philo, long long now,
				const char *action);
long long	ft_print_log(t_philo *philo, const char *action);

long long	ft_check_deadline(t_table *table, long long now);
long long	ft_begin_meal(t_philo *philo);
bool		ft_finish_meal(t_philo *philo);

void		ft_monitor(t_table *table);

#endif