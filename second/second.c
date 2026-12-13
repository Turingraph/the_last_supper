#include<unistd.h>
#include<stdlib.h>
#include <sys/time.h>

u_int64_t	get_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		return (0);
	return ((tv.tv_sec * (u_int64_t)1000) + (tv.tv_usec / 1000));
}

void	ft_putnbr_fd(int n, int fd)
{
	char		coof;
	const int	max_int = 2147483647;
	const int	min_int = -2147483648;

	if (n <= min_int)
		write(fd, "-2147483648", 11);
	else if (n < 0)
	{
		n = -n;
		write(fd, "-", 1);
		ft_putnbr_fd(n, fd);
	}
	else if (n <= 9)
	{
		coof = '0' + n;
		write(fd, &coof, 1);
	}
	else if (n <= max_int)
	{
		ft_putnbr_fd(n / 10, fd);
		ft_putnbr_fd(n % 10, fd);
	}
}

void	write_result(size_t i, u_int64_t time,
	u_int64_t last, u_int64_t wait)
{
	ft_putnbr_fd(i, 1);
	write(1, ". ", 2);
	ft_putnbr_fd(time, 1);
	write(1, "\t= ", 3);
	ft_putnbr_fd(last, 1);
	write(1, " + ", 3);
	ft_putnbr_fd(wait, 1);
	write(1, "\n", 1);
}

int	main(void)
{
	size_t		i;
	u_int64_t	start;
	u_int64_t	last;

	last = 0;
	start = get_time();
	i = 0;
	while (i < 1000 && ((get_time() - start - last < 300 && i > 0) || i == 0))
	{
		if (i > 0)
			write_result(i, get_time() - start, last, 10000 * (i - 1) / 1000);
		else
			write_result(i, get_time() - start, last, 0);
		last = get_time() - start;
		usleep(10000 * i);
		i += 1;
	}
	return (0);
}

/*
cc -Wall -Wextra -Werror second.c
valgrind --leak-check=full --show-leak-kinds=all ./a.out

==2203066== Memcheck, a memory error detector
==2203066== Copyright (C) 2002-2024, and GNU GPL'd, by Julian Seward et al.
==2203066== Using Valgrind-3.24.0 and LibVEX; rerun with -h for copyright info
==2203066== Command: ./a.out
==2203066== 
0. 1    = 0 + 0
1. 3    = 2 + 0
2. 13   = 3 + 10
3. 33   = 13 + 20
==2203066== 
==2203066== HEAP SUMMARY:
==2203066==     in use at exit: 0 bytes in 0 blocks
==2203066==   total heap usage: 0 allocs, 0 frees, 0 bytes allocated
==2203066== 
==2203066== All heap blocks were freed -- no leaks are possible
==2203066== 
==2203066== For lists of detected and suppressed errors, rerun with: -s
==2203066== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
*/