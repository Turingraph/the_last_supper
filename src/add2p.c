#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

typedef struct t_b1b2sum_args
{
	const int	*arr;
	size_t		start;
	size_t		stop;
	pthread_mutex_t	*mutex;
	int			*y;
}	t_b1b2sum_args;

t_b1b2sum_args	init_b1b2sum_args(size_t start,
	size_t stop, const int *arr, int *y)
{
	t_b1b2sum_args	dst;

	dst.arr = arr;
	dst.start = start;
	dst.stop = stop;
	dst.y = y;
	dst.mutex = NULL;
	return (dst);
}

int	*create_intarr(size_t len, const char **str)
{
	int		*arr;
	size_t	i;

	if (len == 0)
		return (NULL);
	arr = malloc(sizeof(int) * len);
	if (arr == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		arr[i] = atoi(str[i]);
		i += 1;
	}
	return (arr);
}

int	sum_intarr(size_t start, size_t stop, const int *arr)
{
	int		y;
	size_t	i;

	if (start >= stop || arr == NULL)
		return (0);
	y = 0;
	i = start;
	while (i < stop)
	{
		y += arr[i];
		i += 1;
	}
	return (y);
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

void	*b1b2sum_action(void *args)
{
	t_b1b2sum_args	*src;
	int				y;

	src = (t_b1b2sum_args *)args;
	y = sum_intarr(src->start, src->stop, src->arr);
	pthread_mutex_lock(src->mutex);
	write(1, "partial sum : ", 14);
	ft_putnbr_fd(y, 1);
	write(1, "\n", 1);
	*(src->y) += y;
	pthread_mutex_unlock(src->mutex);
	return (NULL);
}

void	b1b2sum_main(const int *arr, size_t len)
{
	int				sum;
	pthread_t		b1;
	pthread_t		b2;
	t_b1b2sum_args	b1args;
	t_b1b2sum_args	b2args;
	pthread_mutex_t mutex;

	pthread_mutex_init(&mutex, NULL);
	sum = 0;
	b1args = init_b1b2sum_args(0, len / 2, arr, &sum);
	b2args = init_b1b2sum_args(len / 2, len, arr, &sum);
	b1args.mutex = &mutex;
	b2args.mutex = &mutex;
	pthread_create(&b1, NULL, b1b2sum_action, &b1args);
	pthread_create(&b2, NULL, b1b2sum_action, &b2args);
	pthread_join(b1, NULL);
	pthread_join(b2, NULL);
	pthread_mutex_lock(&mutex);
	write(1, "total sum : ", 12);
	ft_putnbr_fd(sum, 1);
	write(1, "\n", 1);
	pthread_mutex_unlock(&mutex);
	pthread_mutex_destroy(&mutex);
}

int	main(int len, char **str)
{
	int	*arr;

	if (len < 2)
		return (0);
	arr = create_intarr((size_t)(len - 1), (const char **)(str + 1));
	b1b2sum_main((const int *)arr, (size_t)(len - 1));
	free(arr);
}

/*
cc -Wall -Wextra -Werror add2p.c
valgrind --leak-check=full --show-leak-kinds=all ./a.out
*/
