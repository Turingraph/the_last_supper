#include "src.h"

t_agent_arr	destroy_agent_arr(t_agent_arr *dst)
{
	t_agent_arr	out;
	size_t		i;

	out.arr = NULL;
	out.length = 0;
	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (out);
	if (dst->lock_write != NULL)
	{
		pthread_mutex_destroy(dst->lock_write);
		free(dst->lock_write);
		dst->lock_write = NULL;
	}
	i = 0;
	while (i < dst->length)
	{
		pthread_mutex_destroy(&dst->arr[i].life.lock);
		pthread_mutex_destroy(&dst->arr[i].turn_on.lock);
		pthread_mutex_destroy(&dst->arr[i].record_ite.lock_ite);
		pthread_mutex_destroy(&dst->arr[i].record_time.lock_start);
		pthread_mutex_destroy(&dst->arr[i].record_time.lock_last);
		i += 1;
	}
	free(dst->arr);
	dst->arr = NULL;
	dst->length = 0;
	return (*dst);
}

t_agent_arr	destroy_agent_ops(t_agent_arr *dst,
	void (*destroy_options)(t_agent_arr *dst))
{
	t_agent_arr	out;

	out.arr = NULL;
	out.length = 0;
	if (dst == NULL)
		return (out);
	if (destroy_options != NULL)
		destroy_options(dst);
	destroy_agent_arr(dst);
	return (*dst);
}

t_agent	init_agent(size_t id, uint64_t max_ite,
	uint64_t max_wait, pthread_mutex_t *lock_write)
{
	t_agent	dst;

	dst.id = id;
	dst.life.state = true;
	pthread_mutex_init(&dst.life.lock, NULL);
	dst.turn_on.state = false;
	pthread_mutex_init(&dst.turn_on.lock, NULL);
	dst.record_time.last = 0;
	dst.record_time.start = 0;
	dst.record_time.wait_in_lock = 0;
	dst.record_time.wait_out_lock = 0;
	dst.record_time.max_wait = max_wait;
	pthread_mutex_init(&dst.record_time.lock_start, NULL);
	pthread_mutex_init(&dst.record_time.lock_last, NULL);
	dst.record_ite.is_finite_ite = true;
	dst.record_ite.ite = 0;
	dst.record_ite.max_ite = max_ite;
	pthread_mutex_init(&dst.record_ite.lock_ite, NULL);
	dst.lock_write = lock_write;
	dst.options = NULL;
	return (dst);
}

t_agent_arr	create_agent_arr(size_t length,
	uint64_t max_ite, uint64_t max_wait)
{
	size_t		i;
	t_agent_arr	dst;

	if (length < 1)
		return (destroy_agent_arr(NULL));
	dst.length = length;
	dst.arr = malloc(sizeof(t_agent) * length);
	if (dst.arr == NULL)
		return (destroy_agent_arr(NULL));
	dst.lock_write = malloc(sizeof(pthread_mutex_t));
	if (dst.lock_write == NULL)
		return (destroy_agent_arr(&dst));
	pthread_mutex_init(dst.lock_write, NULL);
	i = 0;
	while (i < dst.length)
	{
		dst.arr[i] = init_agent((size_t)i, max_ite, max_wait, dst.lock_write);
		i += 1;
	}
	return (dst);
}

t_agent_arr	create_agents(size_t length, const char **str,
	void (*edit_option)(t_agent *dst, uint64_t option))
{
	t_intarr	input;
	t_agent_arr	dst;
	uint64_t	max_wait;
	size_t		i;

	input = create_intarr(length, str, true);
	if (input.arr == NULL || input.length < 2
		|| input.arr[0] < 1 || input.arr[1] < 1)
		return (destroy_agent_arr(NULL));
	max_wait = 100;
	if (input.length > 2 && input.arr[2] > 100)
		max_wait = (uint64_t)input.arr[2];
	dst = create_agent_arr((size_t)input.arr[0],
			(uint64_t)input.arr[1], max_wait);
	if (dst.arr == NULL || input.length < 3 || edit_option == NULL)
	{
		destroy_intarr(&input);
		return (dst);
	}
	i = 3;
	while (i < input.length && i - 3 < dst.length)
	{
		edit_option(dst.arr + i - 3, (uint64_t)input.arr[i]);
		i += 1;
	}
	destroy_intarr(&input);
	return (dst);
}
