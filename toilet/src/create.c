#include "src.h"

bool	addmutex_toilet_user_args(t_toilet_user *dst, size_t length)
{
	bool			*is_continue;
	pthread_mutex_t	*mutex;
	size_t			i;

	if (length == 0 || dst == NULL)
		return (false);
	is_continue = malloc(sizeof(bool));
	if (is_continue == NULL)
		return (false);
	mutex = malloc(sizeof(pthread_mutex_t));
	if (!mutex)
	{
		free(is_continue);
		return (false);
	}
	*is_continue = true;
	pthread_mutex_init(mutex, NULL);
	i = 0;
	while (i < length)
	{
		dst[i].mutex = mutex;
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
	pthread_mutex_destroy(dst[0].mutex);
	free(dst[0].mutex);
	free(dst);
}

t_toilet_user	*create_toilet_user_args(size_t queue_length,
	size_t time_to_poop, size_t time_to_free, size_t time_to_wait)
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
		dst[i].toilet_time.time_to_free = time_to_free;
		dst[i].toilet_time.time_to_poop = time_to_poop;
		dst[i].toilet_time.time_to_wait = time_to_wait;
		dst[i].mutex = NULL;
		dst[i].is_continue = NULL;
		i += 1;
	}
	if (addmutex_toilet_user_args(dst, queue_length) == false)
	{
		destroy_toilet_user_args(dst);
		return (NULL);
	}
	return (dst);
}
