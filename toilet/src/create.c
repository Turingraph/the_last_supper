#include "src.h"

bool	addmutex_toilet_user_args(t_toilet_user *dst, size_t length)
{
	bool			*is_continue;
	pthread_mutex_t	*toilet_lock;
	pthread_mutex_t	*update_lock;
	pthread_mutex_t	*printf_lock;
	size_t			i;

	if (length == 0 || dst == NULL)
		return (false);
	is_continue = malloc(sizeof(bool));
	if (is_continue == NULL)
		return (false);
	toilet_lock = malloc(sizeof(pthread_mutex_t));
	if (!toilet_lock)
	{
		free(is_continue);
		return (false);
	}
	update_lock = malloc(sizeof(pthread_mutex_t));
	if (!update_lock)
	{
		free(is_continue);
		free(toilet_lock);
		return (false);
	}
	printf_lock = malloc(sizeof(pthread_mutex_t));
	if (!printf_lock)
	{
		free(is_continue);
		free(toilet_lock);
		free(update_lock);
		return (false);
	}
	*is_continue = true;
	pthread_mutex_init(toilet_lock, NULL);
	pthread_mutex_init(update_lock, NULL);
	pthread_mutex_init(printf_lock, NULL);
	i = 0;
	while (i < length)
	{
		dst[i].toilet_lock = toilet_lock;
		dst[i].update_lock = update_lock;
		dst[i].printf_lock = printf_lock;
		dst[i].is_continue = is_continue;
		i += 1;
	}
	return (true);
}

void	destroy_toilet_user_args(t_toilet_user *dst)
{
	if (dst == NULL)
		return ;
	free(dst[0].is_continue);
	if (dst[0].toilet_lock != NULL)
	{
		pthread_mutex_destroy(dst[0].toilet_lock);
		free(dst[0].toilet_lock);
	}
	if (dst[0].update_lock != NULL)
	{
		pthread_mutex_destroy(dst[0].update_lock);
		free(dst[0].update_lock);
	}
	if (dst[0].printf_lock != NULL)
	{
		pthread_mutex_destroy(dst[0].printf_lock);
		free(dst[0].printf_lock);
	}
	free(dst);
}

t_toilet_user	*create_toilet_user_args(size_t queue_length,
	size_t time_to_poop, size_t time_to_wait, size_t *num_pth_toilet)
{
	t_toilet_user	*dst;
	size_t			i;

	if (queue_length < 2)
		return (NULL);
	dst = malloc(sizeof(t_toilet_user) * queue_length);
	if (dst == NULL)
		return (NULL);
	i = 0;
	while (i < queue_length)
	{
		dst[i].id = i;
		dst[i].time_to_wait = time_to_wait;
		dst[i].time_to_poop = time_to_poop;
		dst[i].toilet_lock = NULL;
		dst[i].is_continue = NULL;
		dst[i].printf_lock = NULL;
		dst[i].update_lock = NULL;
		dst[i].num_pth = queue_length;
		dst[i].num_pth_toilet = num_pth_toilet;
		dst[i].last_time = 0;
		i += 1;
	}
	if (addmutex_toilet_user_args(dst, queue_length) == false)
	{
		destroy_toilet_user_args(dst);
		return (NULL);
	}
	return (dst);
}
