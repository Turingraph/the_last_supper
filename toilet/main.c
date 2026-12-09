#include "src/src.h"
#include <sys/time.h>

bool	toilet_emb(const t_toilet_user *dst)
{
	if (dst == NULL
		|| get_time() - get_last_time(dst) > get_size_t(dst->update_lock, dst->time_to_wait))
		return (true);
	return (false);
}

void	*toilet_user_action(void *args)
{
	t_toilet_user	*dst;
	size_t			i;

	dst = (t_toilet_user *)args;
	i = 0;
	while (get_is_continue((const t_toilet_user *)dst) && i < 100)
	{
		write_toilet_action((const t_toilet_user *)dst, E_WAIT, get_time());
		pthread_mutex_lock(dst->toilet_lock);
		write_toilet_action((const t_toilet_user *)dst, E_TOILET, get_time());
		wait_until(get_time() + dst->time_to_poop);
		pthread_mutex_unlock(dst->toilet_lock);
		if (toilet_emb((const t_toilet_user *)dst))
			break;
		else
		{
			write_toilet_action((const t_toilet_user *)dst, E_GOOUT, get_time());
			set_num_pth_toilet(dst);
			while (get_num_pth_toilet((const t_toilet_user *)dst) != dst->num_pth)
				usleep(500);
			set_last_time(dst);
		}
		i += 1;
	}
	return (NULL);
}

void	toilet_main(size_t queue_length,
	size_t time_to_poop, size_t time_to_free)
{
	pthread_t		*pths;
	t_toilet_user	*toilet_users;
	size_t			i;
	size_t			num_pth_toilet;

	if (queue_length < 2)
		return ;
	pths = malloc(sizeof(pthread_t) * queue_length);
	if (pths == NULL)
		return ;
	num_pth_toilet = 0;
	toilet_users = create_toilet_user_args(queue_length,
			time_to_poop, time_to_free, &num_pth_toilet);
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

	if (len < 4)
		return (0);
	queue_length = f_abs(f_atoi((const char *)str[1], NULL, "0123456789",
				f_strlen((const char *)str[1])));
	time_to_poop = f_abs(f_atoi((const char *)str[2], NULL, "0123456789",
				f_strlen((const char *)str[2])));
	time_to_free = f_abs(f_atoi((const char *)str[3], NULL, "0123456789",
				f_strlen((const char *)str[3])));
	toilet_main((size_t)queue_length, (size_t)time_to_poop,
		(size_t)time_to_free);
	return (0);
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/main.out 10 100 100 5000
./out/main.out 3 10 100
*/
