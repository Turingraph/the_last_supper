/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptorsaku <ptorsaku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 19:17:10 by ptorsaku          #+#    #+#             */
/*   Updated: 2026/12/24 13:03:14 by ptorsaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * Purpose: Keep workers away from forks until setup has finished.
 *
 * What it does:
 * 1. Lock state and read the shared start and stop flag.
 * 2. Unlock and return zero on stop, or the start time if published.
 * 3. If there is no start yet, pause for 200 us and check again.
 *
 * Why: A partial startup must not let workers use uninitialized mutexes.
 */
long long	ft_wait_start(t_table *table)
{
	long long	start;
	bool		stop;

	while (true)
	{
		pthread_mutex_lock(&table->table_lock);
		start = table->start;
		stop = table->stop;
		pthread_mutex_unlock(&table->table_lock);
		if (stop)
			return (0);
		if (start)
			return (start);
		usleep(200);
	}
}

/**
 * Purpose: Read the current wall-clock time in microseconds.
 *
 * What it does:
 * 1. Ask gettimeofday() for seconds and microseconds; return zero on error.
 * 2. Convert the seconds to microseconds and add the remaining fraction.
 *
 * Why: The monitor and workers must use the same units for deadlines.
 */
long long	ft_now_us(void)
{
	struct timeval	time;

	if (gettimeofday(&time, NULL) != 0)
		return (0);
	return ((long long)time.tv_sec * 1000000 + time.tv_usec);
}

/**
 * Purpose: Wait for an action to finish while helping detect death.
 *
 * What it does:
 * 1. Under table_lock, read now and check the earliest death deadline.
 * 2. Unlock. Return false on stop or clock failure, true if the action
 *    deadline has been reached.
 * 3. Otherwise sleep until the nearer deadline, capped at 3 ms per pause.
 * 4. Repeat without holding table_lock during the sleep.
 *
 * Why: A worker waiting for an action can report death instead of relying
 * only on main. The requested sleep is not a wakeup guarantee.
 */
bool	ft_wait_until(t_table *table, long long goal_time)
{
	long long	now;
	long long	delay;
	long long	next_death;

	while (true)
	{
		pthread_mutex_lock(&table->table_lock);
		now = ft_now_us();
		next_death = ft_check_deadline(table, now);
		pthread_mutex_unlock(&table->table_lock);
		if (!next_death || !now)
			return (false);
		delay = goal_time - now;
		if (delay <= 0)
			return (true);
		if (delay > 3000)
			delay = 3000;
		if (next_death - now < delay)
			delay = next_death - now;
		usleep((useconds_t)delay);
	}
}

/**
 * Purpose: Space the first fork attempts from the shared start time.
 *
 * What it does:
 * 1. Keep the even-ID delay for tables with an even seat count.
 * 2. Assign each odd-table seat a time slot.
 * 3. Return the initial delay in microseconds.
 *
 * Why: On odd tables, the first and last IDs share a fork.
 */
long long	ft_start_delay(t_philo *philo)
{
	t_table		*table;
	long long	s_t_e_philos;
	long long	order;
	long long	step;
	long long	delay;

	table = philo->table;
	if (table->philo_count == 1)
		return (0);
	if (table->philo_count % 2 == 0)
		return ((philo->id % 2 == 0) * table->eat_us);
	s_t_e_philos = table->philo_count / 2;
	order = ((philo->id - 1) * s_t_e_philos) % (table->philo_count);
	step = (table->eat_us + s_t_e_philos - 1) / s_t_e_philos;
	delay = order * step;
	return (delay);
}
