#include "skibidi.h"

void	destroy_skibidi_arr(t_agent_arr *dst)
{
	int		i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return ;
	if (((t_skibidi *)dst->arr[0].options)->lock_skibidi != NULL)
	{
		pthread_mutex_destroy(((t_skibidi *)dst->arr[0].options)->lock_skibidi);
		free(((t_skibidi *)dst->arr[0].options)->lock_skibidi);
	}
	i = -1;
	while (++i < (int)dst->length && dst->arr[i].options != NULL)
	{
		pthread_mutex_destroy(&((t_skibidi *)dst->arr[i].options)->lock_urge);
		free((t_skibidi *)dst->arr[i].options);
		dst->arr[i].options = NULL;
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

bool	add_skibidi_arr(t_agent_arr *dst)
{
	pthread_mutex_t	*lock_skibidi;
	int				i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (false);
	lock_skibidi = malloc_talk(sizeof(pthread_mutex_t), "add_skibidi_arr");
	if (lock_skibidi == NULL)
		return (false);
	i = -1;
	while (++i < (int)dst->length)
	{
		if (add_skibidi(dst->arr + i, lock_skibidi) == false)
		{
			destroy_skibidi_arr(dst);
			destroy_agent_arr(dst);
			return (false);
		}
	}
	return (true);
}


