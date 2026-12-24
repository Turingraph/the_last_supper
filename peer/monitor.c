/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptorsaku <ptorsaku@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 19:16:07 by ptorsaku          #+#    #+#             */
/*   Updated: 2026/12/24 03:00:47 by ptorsaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * Purpose: Let main watch for expiration or a stop set by a worker.
 *
 * Monitor flow:
 * 1. Lock table_lock and check the earliest deadline using the current time.
 * 2. Unlock table_lock. Return if the check reports that the table stopped.
 * 3. Wait without the lock, then check again using current table state.
 *
 * Why: The saved deadline is a wakeup hint, not proof of death.
 * A worker may start a meal or stop the table while main is waiting.
 */
void	ft_monitor(t_table *table)
{
	long long	next_deathline;
	long long	now;

	while (true)
	{
		pthread_mutex_lock(&table->table_lock);
		next_deathline = ft_check_deadline(table, ft_now_us());
		pthread_mutex_unlock(&table->table_lock);
		if (!next_deathline)
			return ;
		now = ft_now_us();
		if (next_deathline - now > 3000)
			usleep(200);
		while (now && now < next_deathline
			&& (next_deathline - now <= 3000))
			now = ft_now_us();
	}
}
