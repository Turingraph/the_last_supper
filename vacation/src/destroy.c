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
		pthread_mutex_destroy(dst->lock_write);
	free(dst->lock_write);
	dst->lock_write = NULL;
	if (dst->arr[0].life != NULL)
		pthread_mutex_destroy(&dst->arr[0].life->lock);
	free(dst->arr[0].life);
	i = 0;
	while (i < dst->length)
	{
		pthread_mutex_destroy(&dst->arr[i].record_ite.lock_ite);
		pthread_mutex_destroy(&dst->arr[i].record_time.start.lock);
		pthread_mutex_destroy(&dst->arr[i].record_time.start_monitor.lock);
		pthread_mutex_destroy(&dst->arr[i].record_time.last.lock);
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
