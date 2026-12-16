#include "src.h"

t_agent_arr	destroy_agent_arr(t_agent_arr *dst)
{
	t_agent_arr	out;

	out.length = 0;
	out.arr = NULL;
	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (out);
	if (dst->arr[0].lock_write != NULL)
		pthread_mutex_destroy(dst->arr[0].lock_write);
	free(dst->arr[0].lock_write);
	if (dst->arr[0].lock_skibidi != NULL)
		pthread_mutex_destroy(dst->arr[0].lock_skibidi);
	free(dst->arr[0].lock_skibidi);
	free(dst->arr);
	dst->arr = NULL;
	dst->length = 0;
	return (*dst);
}

t_agent	init_agent(size_t i, uint64_t max_wait,
		uint64_t max_ite, uint64_t wait)
{
	t_agent	dst;

	dst.id = (size_t)i;
	dst.alive = false;
	dst.need_skibidi = false;
	dst.record_time.start = 0;
	dst.record_time.wait = wait;
	dst.record_time.max_wait = max_wait;
	dst.record_ite.ite = 0;
	dst.record_ite.max_ite = max_ite;
	pthread_mutex_init(&dst.lock_need_skibidi, NULL);
	pthread_mutex_init(&dst.lock_time, NULL);
	pthread_mutex_init(&dst.lock_alive, NULL);
	pthread_mutex_init(&dst.lock_ite, NULL);
	dst.lock_skibidi = NULL;
	dst.lock_write = NULL;
	return (dst);
}

bool	add_lock(t_agent_arr *dst)
{
	pthread_mutex_t	*lock_skibidi;
	pthread_mutex_t	*lock_write;
	int				i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (false);
	lock_skibidi = malloc(sizeof(pthread_mutex_t));
	lock_write = malloc(sizeof(pthread_mutex_t));
	if (lock_skibidi == NULL || lock_write == NULL)
	{
		free(lock_skibidi);
		free(lock_write);
		return (false);
	}
	pthread_mutex_init(lock_skibidi, NULL);
	pthread_mutex_init(lock_write, NULL);
	i = -1;
	while (++i < (int)dst->length)
	{
		dst->arr[i].lock_skibidi = lock_skibidi;
		dst->arr[i].lock_write = lock_write;
	}
	return (true);
}

t_agent_arr	create_agent_arr(size_t length,
	uint64_t max_wait, uint64_t max_ite, uint64_t wait)
{
	t_agent_arr		dst;
	int				i;

	if (length < 1 || max_wait < 1 || max_ite < 1)
		return (destroy_agent_arr(NULL));
	dst.arr = malloc(sizeof(t_agent) * length);
	if (dst.arr == NULL)
		return (destroy_agent_arr(NULL));
	dst.length = length;
	i = -1;
	while (++i < (int)length)
		dst.arr[i] = init_agent((size_t)i, max_wait, max_ite, wait);
	if (add_lock(&dst) == false)
		return (destroy_agent_arr(&dst));
	return (dst);
}

t_agent_arr	create_agents(size_t length, const char **str)
{
	t_intarr	input;
	t_agent_arr	dst;
	int			i;

	input = create_intarr(length, str);
	if (input.arr == NULL || input.length < 4)
		destroy_intarr(&input);
	if (input.arr == NULL || input.length < 4)
		return (destroy_agent_arr(NULL));
	dst = create_agent_arr((size_t)input.arr[0], (uint64_t)input.arr[1],
			(uint64_t)input.arr[2], (uint64_t)input.arr[3]);
	if (dst.arr == NULL || dst.length == 0)
		destroy_intarr(&input);
	if (dst.arr == NULL || dst.length == 0)
		return (destroy_agent_arr(&dst));
	i = 3;
	while (++i - 4 < (int)dst.length && i < (int)input.length)
	{
		if (input.arr[i] > 0)
			dst.arr[i - 4].record_time.wait = input.arr[i];
		else
			dst.arr[i - 4].record_time.max_wait = -input.arr[i];
	}
	destroy_intarr(&input);
	return (dst);
}
