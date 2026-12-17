#include "skibidi.h"

void	destroy_skibidis(t_agent_arr *dst)
{
	size_t	i;

	if (dst == NULL || dst->arr == NULL
		|| dst->length == 0 || dst->arr[0].options == NULL)
		return ;
	if (((t_skibidi *)dst->arr[0].options)->lock_skibidi != NULL)
	{
		pthread_mutex_destroy(((t_skibidi *)dst->arr[0].options)->lock_skibidi);
		free(((t_skibidi *)dst->arr[0].options)->lock_skibidi);
	}
	i = 0;
	while (i < dst->length && dst->arr[i].options != NULL)
	{
		pthread_mutex_destroy(&((t_skibidi *)dst->arr[i].options)->lock_urge);
		free((t_skibidi *)dst->arr[i].options);
		dst->arr[i].options = NULL;
		i += 1;
	}
}

bool	add_skibidi(t_agent *dst, pthread_mutex_t *lock_skibidi)
{
	t_skibidi	*skibidi;

	if (dst == NULL || lock_skibidi == NULL)
		return (false);
	skibidi = malloc_talk(sizeof(t_skibidi), "add_skibidi");
	if (skibidi == NULL)
		return (false);
	pthread_mutex_init(&skibidi->lock_urge, NULL);
	skibidi->lock_skibidi = lock_skibidi;
	dst->options = (t_skibidi *)skibidi;
	return (true);
}

bool	add_skibidis(t_agent_arr *dst)
{
	pthread_mutex_t	*lock_skibidi;
	size_t			i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (false);
	lock_skibidi = malloc_talk(sizeof(pthread_mutex_t), "add_skibidis");
	if (lock_skibidi == NULL)
		return (false);
	i = 0;
	while (i < dst->length)
	{
		if (add_skibidi(dst->arr + i, lock_skibidi) == false)
		{
			destroy_skibidis(dst);
			return (false);
		}
		i += 1;
	}
	return (true);
}

void	edit_skibidi(t_agent *dst, uint64_t option)
{
	if (dst == NULL)
		return ;
	if (option % 2 == 0)
		dst->record_time.max_wait = option;
	else
		dst->record_time.wait_in_lock = option;
}

t_agent_arr	create_agents_skibidi(size_t length, const char **str)
{
	t_agent_arr	dst;

	dst = create_agents(length, str, edit_skibidi);
	if (dst.arr == NULL || dst.length == 0)
		return (destroy_agent_arr(NULL));
	if (add_skibidis(&dst) == false)
		return (destroy_agent_arr(&dst));
	return (dst);
}
