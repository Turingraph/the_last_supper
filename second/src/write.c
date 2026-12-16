#include "src.h"
#include <stdarg.h>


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

// get_time() - start = last + 10000 * (i - 1) / 1000
// now = last + wait

void	write_args_hbd(t_agent *src, size_t ith, size_t wait)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	pthread_mutex_lock(src->lock_write);
	if (get_recordb(&src->life))
	{
		ft_putnbr_fd(src->id, 1, "0123456789", 1);
		write(1, ".\t", 2);
		ft_putnbr_fd(ith, 1, "0123456789", 1);
		write(1, "th\t", 3);
		ft_putnbr_fd(get_time() - src->record_time.start, 1, "0123456789", 1);
		write(1, "\t= ", 3);
		ft_putnbr_fd(src->record_time.last, 1, "0123456789", 1);
		write(1, "\t+ ", 3);
		ft_putnbr_fd(wait, 1, "0123456789", 1);
		write(1, "\n", 1);
	}
	pthread_mutex_unlock(src->lock_write);
}

void	write_args_die(t_agent *src)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	pthread_mutex_lock(src->lock_write);
	if (get_recordb(&src->life) == true)
	{
		ft_putnbr_fd(src->id, 1, "0123456789", 1);
		write(1, ".\tis die at age ", 16);
		ft_putnbr_fd(src->record_ite.ite, 1, "0123456789", 1);
		write(1, " year old\n", 10);
	}
	pthread_mutex_unlock(src->lock_write);
}
