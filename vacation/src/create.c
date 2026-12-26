#include "src.h"

t_agent	init_agent(size_t id, uint64_t max_ite,
	uint64_t max_wait)
{
	t_agent	dst;

	dst.id = id;
	dst.record_life.state = true;
	pthread_mutex_init(&dst.record_life.lock, NULL);
	dst.turn_on.state = false;
	pthread_mutex_init(&dst.turn_on.lock, NULL);
	dst.record_time.delay_first = 0;
	dst.record_time.wait_in_lock = 0;
	dst.record_time.wait_out_lock = 0;
	dst.record_time.max_wait = max_wait;
	dst.record_time.start.state = 0;
	pthread_mutex_init(&dst.record_time.start.lock, NULL);
	dst.record_time.start_monitor.state = 0;
	pthread_mutex_init(&dst.record_time.start_monitor.lock, NULL);
	dst.record_time.last.state = 0;
	pthread_mutex_init(&dst.record_time.last.lock, NULL);
	dst.record_ite.is_finite_ite = true;
	dst.record_ite.ite = 0;
	dst.record_ite.max_ite = max_ite;
	pthread_mutex_init(&dst.record_ite.lock_ite, NULL);
	dst.record_write = NULL;
	dst.options = NULL;
	return (dst);
}

static void	create_agent_arr_loop(t_agent_arr *dst)
{
	size_t		i;
	t_recordb	*record_write;

	if (!dst || !dst->arr || dst->length == 0)
		return ;
	record_write = create_recordb(true);
	if (!record_write)
	{
		destroy_agent_arr(dst);
		return ;
	}
	dst->arr[0].record_write = record_write;
	i = 1;
	while (i < dst->length)
	{
		dst->arr[i] = init_agent((size_t)i,
				dst->arr[0].record_ite.max_ite,
				dst->arr[0].record_time.max_wait);
		dst->arr[i].record_write = record_write;
		i += 1;
	}
}

t_agent_arr	create_agent_arr(size_t length,
	uint64_t max_ite, uint64_t max_wait)
{
	t_agent_arr	dst;

	if (length < 1)
		return (destroy_agent_arr(NULL));
	dst.length = length;
	dst.arr = malloc(sizeof(t_agent) * length);
	if (dst.arr == NULL)
		return (destroy_agent_arr(NULL));
	dst.arr[0] = init_agent((size_t)0, max_ite, max_wait);
	create_agent_arr_loop(&dst);
	dst.record_write = dst.arr[0].record_write;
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
