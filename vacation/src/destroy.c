#include "src.h"


t_agent_arr	destroy_agent_arr(t_agent_arr *dst)
{
	t_agent_arr	out;
	size_t		i;

	out.arr = NULL;
	out.length = 0;
	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (out);
	if (dst->record_write != NULL)
		pthread_mutex_destroy(&dst->record_write->lock);
	free(dst->record_write);
	dst->record_write = NULL;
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
