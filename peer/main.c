/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptorsaku <ptorsaku@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 21:11:18 by ptorsaku          #+#    #+#             */
/*   Updated: 2026/12/24 02:05:23 by ptorsaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * Purpose: Read one positive decimal int from an argument.
 *
 * What it does:
 * 1. Skip one optional plus sign, then read decimal digits.
 * 2. Check against INT_MAX.
 * 3. Return zero for wrong format input.
 *
 * Why: Invalid input must not reach setup, even if the number is too large.
 */
static int	ft_positive(const char *s)
{
	long	value;

	if (*s == '+')
		s++;
	value = 0;
	while (*s >= '0' && *s <= '9')
	{
		value = (value * 10) + (*s - '0');
		if (value > INT_MAX)
			return (0);
		s++;
	}
	if (*s)
		return (0);
	return ((int)value);
}

/**
 * Purpose: Turn command-line arguments into the table's settings.
 *
 * What it does:
 * 1. Require four values, with an optional fifth for the meal goal.
 * 2. Store the seat count and convert the three durations from ms to us.
 * 3. Set the optional goal and start with every seat still below it.
 * 4. Return STATUS_OK for valid arguments or STATUS_INVALID_ARGS otherwise.
 *
 * Why: Workers need valid durations and one consistent time unit.
 */
static t_status	ft_parse(t_table *table, int argc, char **argv)
{
	if (argc != 5 && argc != 6)
		return (STATUS_INVALID_ARGS);
	table->philo_count = ft_positive(argv[1]);
	table->die_us = 1000 * (long long)ft_positive(argv[2]);
	table->eat_us = 1000 * (long long)ft_positive(argv[3]);
	table->sleep_us = 1000 * (long long)ft_positive(argv[4]);
	if (argc == 6)
		table->eat_goal = ft_positive(argv[5]);
	table->remain_philo = table->philo_count;
	if (table->philo_count && table->die_us && table->eat_us
		&& table->sleep_us && (argc == 5 || table->eat_goal))
		return (STATUS_OK);
	return (STATUS_INVALID_ARGS);
}

/**
 * Report table setup and worker startup failures to stderr.
 * For STATUS_MUTEX_FAILED,
 * from_start_worker selects the fork mutex message when true
 * and the table state mutex message when false.
 */
static void	ft_report_error(t_status status, bool from_start_worker)
{
	if (status == STATUS_SIZE_OVERFLOW)
		write(2, "philo: table array size overflow\n", 33);
	else if (status == STATUS_ALLOC_FAILED)
		write(2, "philo: could not allocate table arrays\n", 39);
	else if (status == STATUS_MUTEX_FAILED)
	{
		if (from_start_worker)
			write(2, "philo: could not initialize a fork mutex\n", 41);
		else
			write(2, "philo: could not initialize the table state mutex\n", 50);
	}
	else if (status == STATUS_THREAD_FAILED)
		write(2, "philo: could not create thread\n", 31);
	else if (status == STATUS_CLOCK_FAILED)
		write(2, "philo: could not read the start time\n", 37);
}

/**
 * Purpose: Own the table from argument parsing through shutdown.
 *
 * Overall flow:
 * 1. Zero the table with memset(), then parse and validate the arguments.
 * 2. Call ft_init_table() to allocate the arrays and initialize the state lock.
 * 3. Call ft_start_workers() to initialize fork locks, create workers and
 *    set the shared start time. Workers wait until this value is set
 *    before continuing their routines.
 * 4. Run ft_monitor() on success, or report the startup error.
 * 5. Call ft_close_table() after successful init, even if startup fails.
 * 6. Return 0 after a normal stop, or 1 on invalid input or startup failure.
 *
 * A failed startup may leave mutexes to destroy and workers to join.
 */
int	main(int argc, char **argv)
{
	t_table		table;
	t_status	status;

	memset(&table, 0, sizeof(table));
	status = ft_parse(&table, argc, argv);
	if (status == STATUS_INVALID_ARGS)
	{
		write(2, "philo: invalid arguments\n", 25);
		return (1);
	}
	status = ft_init_table(&table);
	if (status != STATUS_OK)
	{
		ft_report_error(status, false);
		return (1);
	}
	status = ft_start_workers(&table);
	if (status == STATUS_OK)
		ft_monitor(&table);
	else
		ft_report_error(status, true);
	ft_close_table(&table);
	return (status != STATUS_OK);
}
