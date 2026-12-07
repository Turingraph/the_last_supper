#include "src/src.h"
#include <sys/time.h>

size_t	get_current_time(void)
{
	struct timeval	time;

	if (gettimeofday(&time, NULL) == -1)
		write(2, "gettimeofday() error\n", 22);
	return ((size_t)(time.tv_sec * 1000 + time.tv_usec / 1000));
}

void	*toilet_user_action(void *args)
{
	t_toilet_user	*dst;
	size_t			current;
	size_t			i;

	current = get_current_time();
	dst = (t_toilet_user *)args;
	i = 0;
	while (dst->is_continue[0] && i < 100)
	{
		if (get_current_time() - current > dst->toilet_time.time_to_wait)
		{
			pthread_mutex_lock(dst->mutex);
			ft_putnbr_fd(dst->id, 1, "0123456789", 1);
			write(1, " make embarrassing mistake.\n", 28);
			dst->is_continue[0] = false;
			pthread_mutex_unlock(dst->mutex);
		}
		else if (dst->is_continue[0])
		{
			pthread_mutex_lock(dst->mutex);
			ft_putnbr_fd(i, 1, "0123456789", 1);
			write(1, "\t", 1);
			ft_putnbr_fd(dst->id, 1, "0123456789", 1);
			write(1, " go to toilet.\n", 15);
			usleep(dst->toilet_time.time_to_poop);
			ft_putnbr_fd(i, 1, "0123456789", 1);
			write(1, "\t", 1);
			ft_putnbr_fd(dst->id, 1, "0123456789", 1);
			write(1, " stop use toilet.\n", 18);
			pthread_mutex_unlock(dst->mutex);
			usleep(dst->toilet_time.time_to_free);
			current = get_current_time();
		}
		i += 1;
	}
	return (NULL);
}

void	toilet_main(size_t queue_length,
	size_t time_to_poop, size_t time_to_free, size_t time_to_wait)
{
	pthread_t		*pths;
	t_toilet_user	*toilet_users;
	size_t			i;

	if (queue_length < 2)
		return ;
	pths = malloc(sizeof(pthread_t) * queue_length);
	if (pths == NULL)
		return ;
	toilet_users = create_toilet_user_args(queue_length,
			time_to_poop, time_to_free, time_to_wait);
	i = 0;
	while (i < queue_length)
	{
		pthread_create(pths + i, NULL, toilet_user_action, toilet_users + i);
		i += 1;
	}
	i = 0;
	while (i < queue_length)
	{
		pthread_join(pths[i], NULL);
		i += 1;
	}
	destroy_toilet_user_args(toilet_users);
	free(pths);
}

int	main(int len, char **str)
{
	int	queue_length;
	int	time_to_poop;
	int	time_to_free;
	int	time_to_wait;

	if (len < 5)
		return (0);
	queue_length = f_abs(f_atoi((const char *)str[1], NULL, "0123456789",
				f_strlen((const char *)str[1])));
	time_to_poop = f_abs(f_atoi((const char *)str[2], NULL, "0123456789",
				f_strlen((const char *)str[2])));
	time_to_free = f_abs(f_atoi((const char *)str[3], NULL, "0123456789",
				f_strlen((const char *)str[3])));
	time_to_wait = f_abs(f_atoi((const char *)str[4], NULL, "0123456789",
				f_strlen((const char *)str[4])));
	toilet_main((size_t)queue_length, (size_t)time_to_poop,
		(size_t)time_to_free, (size_t)time_to_wait);
	return (0);
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/main.out 10 100 100 5000
./out/main.out 10 100 100 5000
*/