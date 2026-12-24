/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   table.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptorsaku <ptorsaku@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 19:17:16 by ptorsaku          #+#    #+#             */
/*   Updated: 2026/12/24 03:10:22 by ptorsaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * Purpose: Allocate the shared table resources before any worker starts.
 *
 * What it does:
 * 1. Check the count before multiplying so each array's byte count
 *    passed to malloc() fits in size_t.
 * 2. Allocate one seat record and one fork mutex slot per philosopher.
 * 3. Initialize table_lock if both allocations succeed.
 * 4. Return STATUS_OK when the table is ready.
 * 5. On failure, free allocated arrays and return the error status.
 *
 * Why: Setup must not leave a partially allocated table behind.
 */
t_status	ft_init_table(t_table *table)
{
	size_t		count;
	t_status	status;
	bool		check_philos;
	bool		check_forks;

	count = (size_t)table->philo_count;
	check_philos = (count > ((size_t)-1) / sizeof(*table->philo_array));
	check_forks = (count > ((size_t)-1) / sizeof(*table->fork_array));
	if (check_philos || check_forks)
		return (STATUS_SIZE_OVERFLOW);
	table->philo_array = malloc(count * sizeof(*table->philo_array));
	table->fork_array = malloc(count * sizeof(*table->fork_array));
	if (!table->philo_array || !table->fork_array)
		status = STATUS_ALLOC_FAILED;
	else if (pthread_mutex_init(&table->table_lock, NULL) != 0)
		status = STATUS_MUTEX_FAILED;
	else
		return (STATUS_OK);
	free(table->philo_array);
	free(table->fork_array);
	return (status);
}

/**
 * Purpose: Set up one seat and its two shared fork references.
 *
 * What it does:
 * 1. Assign ID i + 1, point back to the table and zero the meal fields.
 * 2. Point to forks i and (i + 1) % count, wrapping at the last seat.
 * 3. Swap the wraparound pair to put the lower index first.
 *
 * Why: Neighbors share the same mutexes; ascending order prevents cycles.
 */
static void	ft_seat(t_table *table, int i)
{
	t_philo	*philo;
	int		next_fork;

	philo = &table->philo_array[i];
	next_fork = (i + 1) % (table->philo_count);
	philo->table = table;
	philo->id = i + 1;
	philo->meals_count = 0;
	philo->lastmeal = 0;
	philo->first_fork = &table->fork_array[i];
	philo->second_fork = &table->fork_array[next_fork];
	if (next_fork < i)
	{
		philo->first_fork = &table->fork_array[next_fork];
		philo->second_fork = &table->fork_array[i];
	}
}

/**
 * Purpose: Start all workers before opening the shared start gate.
 *
 * What it does:
 * 1. Init each fork mutex and count it, then set up the matching seat.
 * 2. Create that seat's worker and count it only on success.
 * 3. Return a distinct status if thread creation fails.
 * 4. Publish ft_now_us() under table_lock after all seats are ready.
 * 5. Return distinct error statuses for mutex, thread and clock failures.
 *
 * Why: Main can report the cause and use the counts to clean up safely.
 */
t_status	ft_start_workers(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->philo_count)
	{
		if (pthread_mutex_init(&table->fork_array[i], NULL) != 0)
			return (STATUS_MUTEX_FAILED);
		table->forks_ready++;
		ft_seat(table, i);
		if (pthread_create(&table->philo_array[i].thread, NULL,
				ft_worker, &table->philo_array[i]) != 0)
			return (STATUS_THREAD_FAILED);
		table->threads_ready++;
		i++;
	}
	pthread_mutex_lock(&table->table_lock);
	table->start = ft_now_us();
	pthread_mutex_unlock(&table->table_lock);
	if (table->start == 0)
		return (STATUS_CLOCK_FAILED);
	return (STATUS_OK);
}

/**
 * Purpose: Stop workers and release all successfully created resources.
 *
 * What it does:
 * 1. Set stop under table_lock, then unlock before waiting for workers.
 * 2. Join only threads counted in threads_ready.
 * 3. Destroy only forks counted in forks_ready, then destroy table_lock.
 * 4. Free the fork and seat arrays. The caller must not reuse them.
 *
 * Why: Destroying a lock or freeing the table before join can leave a
 * worker using a resource that no longer exists.
 */
void	ft_close_table(t_table *table)
{
	int		i;

	pthread_mutex_lock(&table->table_lock);
	table->stop = true;
	pthread_mutex_unlock(&table->table_lock);
	i = 0;
	while (i < table->threads_ready)
		pthread_join(table->philo_array[i++].thread, NULL);
	i = 0;
	while (i < table->forks_ready)
		pthread_mutex_destroy(&table->fork_array[i++]);
	pthread_mutex_destroy(&table->table_lock);
	free(table->fork_array);
	free(table->philo_array);
}
