/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptorsaku <ptorsaku@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 19:16:53 by ptorsaku          #+#    #+#             */
/*   Updated: 2026/12/24 02:08:37 by ptorsaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * Purpose: Compute one seat's absolute death deadline in microseconds.
 *
 * What it does:
 * 1. Use lastmeal if the seat has eaten, or the table start if not.
 * 2. Add die_us and return the result. The caller holds table_lock.
 *
 * Why: The first meal and all later meals must use the same deadline rule.
 */
static long long	ft_find_deadline(t_philo *philo)
{
	if (philo->lastmeal)
		return (philo->lastmeal + philo->table->die_us);
	return (philo->table->start + philo->table->die_us);
}

/**
 * Purpose: Remember which seat runs out of time first in nearest_deathline.
 *
 * What it does:
 * 1. Start with the first seat as the candidate.
 * 2. Scan the rest and replace it whenever a strictly earlier time is found.
 * 3. Keep table_lock locked throughout the scan (held by the caller).
 *
 * Why: Later checks can use one cached seat instead of scanning every time.
 */
static void	ft_check_next_dead(t_table *table)
{
	int	i;

	table->nearest_deathline = &table->philo_array[0];
	i = 1;
	while (i < table->philo_count)
	{
		if (ft_find_deadline(&table->philo_array[i])
			< ft_find_deadline(table->nearest_deathline))
			table->nearest_deathline = &table->philo_array[i];
		i++;
	}
}

/**
 * Purpose: Check the earliest table deadline and report death exactly once.
 *
 * What it does:
 * 1. With table_lock held by the caller, return zero if stop is already set.
 * 2. Find nearest_deathline if needed. Return its deadline if ahead.
 * 3. On expiration, set stop, log died under table_lock and return zero.
 *
 * Why: A worker must not start a new meal or stop for quota ahead of an
 * already expired seat. Keeping the lock also prevents duplicate reports.
 */
long long	ft_check_deadline(t_table *table, long long now)
{
	long long	deadline;

	if (table->stop)
		return (0);
	if (!table->nearest_deathline)
		ft_check_next_dead(table);
	deadline = ft_find_deadline(table->nearest_deathline);
	if (now < deadline)
		return (deadline);
	table->stop = true;
	ft_print_locked_log(table->nearest_deathline, now, "died");
	return (0);
}

/**
 * Purpose: Record the start of a valid meal while holding both forks.
 *
 * What it does:
 * 1. Lock table_lock, read now and reject the meal if the clock fails
 *    or the table has stopped or expired. Return zero in those cases.
 * 2. Update lastmeal. Rescan if this seat was nearest_deathline.
 * 3. Log eating under table_lock, unlock and return the start time in us.
 *
 * Why: A late meal must not replace the timestamp that proves expiration.
 */
long long	ft_begin_meal(t_philo *philo)
{
	t_table		*table;
	long long	now;

	table = philo->table;
	pthread_mutex_lock(&table->table_lock);
	now = ft_now_us();
	if (!now || !ft_check_deadline(table, now))
		now = 0;
	else
	{
		philo->lastmeal = now;
		if (table->nearest_deathline == philo)
			ft_check_next_dead(table);
		ft_print_locked_log(philo, now, "is eating");
	}
	pthread_mutex_unlock(&table->table_lock);
	return (now);
}

/**
 * Purpose: Count a completed meal only if no seat has already expired.
 *
 * What it does:
 * 1. With both forks still held after the eating wait, lock table_lock
 *    and check the table's earliest deadline before counting anything.
 * 2. If eat_goal exists and this seat is below it, increment meals_count.
 * 3. When a seat first reaches eat_goal, decrement remain_philo.
 * 4. Set stop when remain_philo reaches zero. Unlock and return !stop.
 *
 * Why: Checking only the current seat could let quota hide another death.
 * A full seat may keep eating but must not decrement remain_philo again.
 */
bool	ft_finish_meal(t_philo *philo)
{
	t_table		*table;
	bool		again;
	long long	now;

	table = philo->table;
	pthread_mutex_lock(&table->table_lock);
	now = ft_now_us();
	if (now && (ft_check_deadline(table, now)) && (table->eat_goal)
		&& (philo->meals_count < table->eat_goal))
	{
		philo->meals_count++;
		if (philo->meals_count == table->eat_goal)
			table->remain_philo--;
		if (!(table->remain_philo))
			table->stop = true;
	}
	again = !(table->stop);
	pthread_mutex_unlock(&table->table_lock);
	return (again);
}
