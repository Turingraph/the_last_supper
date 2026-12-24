/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptorsaku <ptorsaku@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 19:16:38 by ptorsaku          #+#    #+#             */
/*   Updated: 2026/12/24 13:06:05 by ptorsaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * Purpose: Handle a one-seat table without trying to eat.
 *
 * What it does:
 * 1. Lock its only fork and try to log the pickup.
 * 2. Wait until the shared start plus time to die, or until stop.
 * 3. Release the fork. No meal is recorded.
 *
 * Why: Both fork references point to the same mutex for one seat.
 * Locking it twice here would block instead of letting the seat die.
 */
static void	ft_alone(t_philo *philo, long long start)
{
	pthread_mutex_lock(philo->first_fork);
	ft_print_log(philo, "has taken a fork");
	ft_wait_until(philo->table, start + philo->table->die_us);
	pthread_mutex_unlock(philo->first_fork);
}

/**
 * Purpose: Take a synchronized snapshot of the shared stop flag.
 *
 * What it does:
 * 1. Lock table_lock. The caller must not already hold it.
 * 2. Copy the stop flag into a local variable.
 * 3. Unlock table_lock and return the copied value.
 *
 * Why: A plain read could race with a write. The returned value is a
 * snapshot and the shared flag may change after unlocking.
 */
static bool	ft_is_stopped(t_table *table)
{
	bool	stop;

	pthread_mutex_lock(&table->table_lock);
	stop = table->stop;
	pthread_mutex_unlock(&table->table_lock);
	return (stop);
}

/**
 * Purpose: Run one eating attempt while owning both required forks.
 *
 * What it does:
 * 1. Lock first_fork, then second_fork, logging each pickup.
 * 2. Start a meal only if the table is running and no seat has expired.
 * 3. Wait for the full eat time before calling ft_finish_meal().
 * 4. Release both forks on every path. Return true only to continue.
 *
 * Why: Counting before the wait or releasing forks early breaks the meal.
 */
static bool	ft_eat(t_philo *philo)
{
	long long	start;
	bool		again;
	t_table		*table;

	pthread_mutex_lock(philo->first_fork);
	ft_print_log(philo, "has taken a fork");
	pthread_mutex_lock(philo->second_fork);
	ft_print_log(philo, "has taken a fork");
	table = philo->table;
	start = ft_begin_meal(philo);
	again = start && ft_wait_until(table, start + table->eat_us)
		&& ft_finish_meal(philo);
	pthread_mutex_unlock(philo->second_fork);
	pthread_mutex_unlock(philo->first_fork);
	return (again);
}

/**
 * Purpose: Sleep and think between meals without holding either fork.
 *
 * What it does:
 * 1. Log sleep and use its timestamp to wait for the full sleep duration.
 * 2. Log thinking. Return false if either stage sees a stop.
 * 3. On an odd table, wait for eat_us + eat_us / (philo_count / 2)
 *    minus sleep_us if positive. Otherwise continue without extra delay.
 *
 * Why: Keep the sleep duration tied to its log, and give odd tables
 * a better chance to share forks. The think delay is not a fairness rule.
 */
static bool	ft_rest(t_philo *philo)
{
	t_table		*table;
	long long	start;
	long long	delay;

	table = philo->table;
	start = ft_print_log(philo, "is sleeping");
	if (!start || !ft_wait_until(table, start + table->sleep_us))
		return (false);
	start = ft_print_log(philo, "is thinking");
	if (!start)
		return (false);
	delay = table->eat_us + (table->eat_us / (table->philo_count / 2))
		- table->sleep_us;
	if ((table->philo_count) % 2 && (delay > 0))
		return (ft_wait_until(table, start + delay));
	return (true);
}

/**
 * Purpose: Run one philosopher from the shared start until shutdown.
 *
 * Worker flow:
 * 1. Wait for all seats and forks to be ready. Exit if startup stopped.
 * 2. For one seat, run ft_alone() and exit.
 * 3. Stagger the first fork attempt from the shared start.
 * 4. Repeat ft_eat() then ft_rest() to eat, sleep and think.
 * 5. Exit when the table stops or either step says not to continue.
 *
 * Why: Each worker follows the same rules without running ahead of setup.
 */
void	*ft_worker(void *arg)
{
	t_philo		*philo;
	long long	start;
	long long	delay;

	philo = arg;
	start = ft_wait_start(philo->table);
	if (!start)
		return (NULL);
	if (philo->table->philo_count == 1)
	{
		ft_alone(philo, start);
		return (NULL);
	}
	delay = ft_start_delay(philo);
	if (delay && ft_print_log(philo, "is thinking"))
		ft_wait_until(philo->table, start + delay);
	while (!ft_is_stopped(philo->table) && ft_eat(philo))
	{
		if (!ft_rest(philo))
			break ;
	}
	return (NULL);
}
