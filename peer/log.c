/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ptorsaku <ptorsaku@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 19:15:49 by ptorsaku          #+#    #+#             */
/*   Updated: 2026/12/24 03:30:26 by ptorsaku         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/**
 * Purpose: Append a nonnegative number to the output buffer in decimal.
 *
 * What it does:
 * 1. If there is more than one digit, append the higher digits recursively.
 * 2. Append the final digit and advance the length.
 *
 * Why: The caller can build a whole line before writing, without a
 * terminating NUL or a buffered formatted print.
 */
static void	ft_add_digit(char *line, int *len, long long n)
{
	if (n >= 10)
		ft_add_digit(line, len, n / 10);
	line[(*len)] = (char)((n % 10) + '0');
	(*len)++;
}

/**
 * Purpose: Write one complete timestamped log line.
 *
 * What it does:
 * 1. Convert now minus the table start to elapsed milliseconds, at least 0.
 * 2. Append the time, seat ID, action and newline to a local buffer.
 * 3. Ask write() to send the whole line, with table_lock held by the caller.
 *
 * Why: The lock keeps lines in order. This helper does not test stop,
 * so ft_check_deadline() can still print died after setting the flag.
 */
void	ft_print_locked_log(t_philo *philo, long long now, const char *action)
{
	char		line[50];
	long long	ms;
	int			len;

	ms = (now - (philo->table->start)) / 1000;
	if (ms < 0)
		ms = 0;
	len = 0;
	ft_add_digit(line, &len, ms);
	line[len++] = ' ';
	ft_add_digit(line, &len, philo->id);
	line[len++] = ' ';
	while (*action)
		line[len++] = *action++;
	line[len++] = '\n';
	write(1, line, len);
}

/**
 * Purpose: Print a routine action only while the table is running.
 *
 * What it does:
 * 1. Lock table_lock and skip logging if stop is already set.
 * 2. Read the clock and check the earliest death deadline.
 * 3. Log the action only if the clock is valid and no seat has expired.
 * 4. Unlock and return the timestamp in us, or zero on failure or stop.
 *
 * Why: Checking the deadline and printing under the same lock prevents
 * ordinary actions from being logged after a detected expiration.
 */
long long	ft_print_log(t_philo *philo, const char *action)
{
	t_table		*table;
	long long	now;

	table = philo->table;
	pthread_mutex_lock(&table->table_lock);
	now = 0;
	if (!table->stop)
	{
		now = ft_now_us();
		if (now && ft_check_deadline(table, now))
			ft_print_locked_log(philo, now, action);
		else
			now = 0;
	}
	pthread_mutex_unlock(&table->table_lock);
	return (now);
}
