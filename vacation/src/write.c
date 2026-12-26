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

void	write_agent(t_agent *src, void *option,
	void (*write_action)(t_agent *src, void *option))
{
	if (src == NULL || src->record_write == NULL || write_action == NULL)
		return ;
	pthread_mutex_lock(&src->record_write->lock);
	if (src->record_write->state)
		write_action(src, option);
	pthread_mutex_unlock(&src->record_write->lock);
}

void	write_default_die(t_agent *src, void *option)
{
	if (src == NULL || option != NULL)
		return ;
	ft_putnbr_fd(src->id, 1, "0123456789", 1);
	write(1, " was ", 5);
	ft_putnbr_fd(get_recordi_ite(&src->record_ite), 1, "0123456789", 1);
	write(1, " year old.\tR.I.P. & Memento mori\n", 33);
}

/*
void	write_debug_time(t_agent *src)
{
	uint64_t	out;

	if (src == NULL)
		return ;
	pthread_mutex_lock(src->lock_write);
	write(1, "***** record_time *****\n", 24);
	write(1, "start:\t", 7);
	out = get_recordt_start(&src->record_time, false);
	ft_putnbr_fd(out, 1, "0123456789", 1);
	write(1, "\nlast:\t", 7);
	ft_putnbr_fd(get_recordt_last(&src->record_time), 1, "0123456789", 1);
	write(1, "\nget_time:\t", 11);
	ft_putnbr_fd(get_time(), 1, "0123456789", 1);
	write(1, "\nnow now:\t", 10);
	out = get_time() - get_recordt_last(&src->record_time);
	out = out - get_recordt_start(&src->record_time, false);
	ft_putnbr_fd(out, 1, "0123456789", 1);
	write(1, " < ", 3);
	ft_putnbr_fd(src->record_time.max_wait, 1, "0123456789", 1);
	write(1, "\n***** record_ite *****\nmax_ite:\t", 33);
	ft_putnbr_fd(src->record_ite.max_ite, 1, "0123456789", 1);
	write(1, "\nite:\t", 6);
	ft_putnbr_fd(src->record_ite.ite, 1, "0123456789", 1);
	write(1, "\n", 1);
	if (schrodinger_time(&src->record_time, false))
		write(1, "status: not starve\n", 19);
	else
		write(1, "status: starve\n", 15);
	pthread_mutex_unlock(src->lock_write);
}
*/
