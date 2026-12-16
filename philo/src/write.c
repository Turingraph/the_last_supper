#include "src.h"

// time : O(1)
// space: O(1)
size_t	display_int(int fd, long x, const char *base, bool is_write)
{
	size_t	i;
	long	d;
	char	coef;
	size_t	len;

	if (base == NULL)
		return (0);
	i = 0;
	len = ft_strlen(base);
	d = 1;
	while (d < x)
		d *= len;
	if (d > x)
		d /= len;
	while (d > 0)
	{
		coef = base[x / d];
		if (is_write == true)
			write(fd, &coef, 1);
		x = x % d;
		d /= len;
		i += 1;
	}
	return (i);
}

/**
 * Write an integer to a file descriptor using the specified base.
 *
 * The output is padded with the first character of base until it
 * reaches digits characters.
 *
 * time/space: O(n) / O(1)
 * 
 * status: public api
 *
 * @param n integer to write
 * @param fd file descriptor used for output
 * @param base numeric base used for representation, return 0 if base is NULL
 * @param digits minimum number of characters to write
 *
 * @return number of characters written
 */
size_t	ft_putnbr_fd(int n, int fd, const char *base, size_t digits)
{
	size_t	i;
	size_t	j;

	if (base != NULL)
	{
		i = 0;
		j = 0;
		if (n > 0)
			j = display_int(fd, (long)n, base, 0);
		else if (n < 0)
		{
			n *= -1;
			j = display_int(fd, n, base, 0);
			i += (size_t)write(fd, "-", 1);
		}
		if (j > digits)
			j = digits;
		while (i < digits - j)
			i += (size_t)write(fd, base, 1);
		if (n != 0)
			i += display_int(fd, n, base, 1);
		return (i);
	}
	return (0);
}

// ◦ timestamp_in_ms X is sleeping
// ◦ timestamp_in_ms X is thinking

void	write_say_action(t_say_action src, bool newline)
{
	if (newline)
		write(1, " ", 1);
	if (src == SAY_DIE)
		write(1, "died", 4);
	if (src == SAY_EAT)
		write(1, "is eating", 9);
	if (src == SAY_FORK_LEFT)
		write(1, "has taken a left fork", 21);
	if (src == SAY_FORK_RIGHT)
		write(1, "has taken a right fork", 22);
	// if (src == SAY_FORK_LEFT || src == SAY_FORK_RIGHT)
		// write(1, "has taken a fork", 16);
	if (src == SAY_SLEEP)
		write(1, "is sleeping", 11);
	if (src == SAY_THINK)
		write(1, "is thinking", 11);
	if (newline)
		write(1, "\n", 1);
}

// get_time() - start = last + 10000 * (i - 1) / 1000
// now = last + wait

void	write_args_action(t_agent *src, t_say_action act)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	pthread_mutex_lock(src->lock_write);
	if (get_recordb(&src->life) == true)
	{
		ft_putnbr_fd(get_time() - get_recordt_start(src), 1, "0123456789", 1);
		write(1, "\t", 1);
		ft_putnbr_fd(src->id, 1, "0123456789", 1);
		write_say_action(act, true);
	}
	pthread_mutex_unlock(src->lock_write);
}
