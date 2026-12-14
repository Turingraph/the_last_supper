#include "src.h"

t_agents_arr	destroy_agents_arr(t_agents_arr *dst)
{
	t_agents_arr	out;
	int				i;

	out.length = 0;
	out.arr = NULL;
	if (dst == NULL)
		return (out);
	if (dst->length > 0 && dst->arr != NULL && dst->arr[0].lock != NULL)
	{
		pthread_mutex_destroy(&dst->arr[0].lock->lock_write);
		free(dst->arr[0].lock);
	}
	i = -1;
	while (dst->arr != NULL && ++i < (int)dst->length)
	{
		pthread_mutex_destroy(&dst->arr[i].lock_alive);
		pthread_mutex_destroy(&dst->arr[i].lock_ite);
		pthread_mutex_destroy(&dst->arr[i].lock_time);
	}
	free(dst->arr);
	dst->arr = NULL;
	dst->length = 0;
	return (*dst);
}

bool	add_lock(t_agents_arr *arr)
{
	t_lock	*dst;
	int		i;

	if (arr == NULL)
		return (false);
	dst = malloc(sizeof(t_lock));
	if (dst == NULL)
		return (false);
	pthread_mutex_init(&dst->lock_write, NULL);
	dst->arr = *arr;
	i = -1;
	while (++i < (int)arr->length)
		arr->arr[i].lock = dst;
	return (true);
}

bool	add_record(t_agents_arr *dst,
	u_int64_t max_wait, u_int64_t max_ite)
{
	int	i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (false);
	i = -1;
	while (++i < (int)dst->length)
	{
		dst->arr[i].record_time.last = 0;
		dst->arr[i].record_time.start = 0;
		dst->arr[i].record_time.max_wait = max_wait;
		pthread_mutex_init(&dst->arr[i].lock_time, NULL);
		dst->arr[i].record_ite.ite = 0;
		dst->arr[i].record_ite.max_ite = max_ite;
		pthread_mutex_init(&dst->arr[i].lock_ite, NULL);
	}
	return (true);
}

t_agents_arr	create_agents_arr(size_t length,
	u_int64_t max_wait, u_int64_t max_ite)
{
	t_agents_arr	dst;
	int				i;

	if (length < 1 || max_wait < 2 || max_ite < 2)
		return (destroy_agents_arr(NULL));
	dst.length = length;
	dst.arr = malloc(sizeof(t_agent) * length);
	if (dst.arr == NULL)
		return (destroy_agents_arr(NULL));
	i = -1;
	while (++i < (int)length)
	{
		dst.arr[i].alive = false;
		dst.arr[i].id = (size_t)i;
		dst.arr[i].lock = NULL;
		pthread_mutex_init(&dst.arr[i].lock_alive, NULL);
	}
	if (add_record(&dst, max_wait, max_ite) == false || add_lock(&dst) == false)
		return (destroy_agents_arr(&dst));
	return (dst);
}

t_agents_arr	create_agents(size_t length, const char **str)
{
	t_agents_arr	dst;
	t_intarr		input;
	int				i;

	input = create_intarr(length, str);
	if (input.arr == NULL || input.length < 3 || input.arr[0] > 100
		|| input.arr[0] < 1 || input.arr[1] < 2 || input.arr[2] < 2)
	{
		destroy_intarr(&input);
		return (destroy_agents_arr(NULL));
	}
	dst = create_agents_arr((size_t)input.arr[0],
			(u_int64_t)input.arr[1], (u_int64_t)input.arr[2]);
	if (dst.arr == NULL || dst.length == 0)
		destroy_intarr(&input);
	if (dst.arr == NULL || dst.length == 0)
		return (dst);
	i = 2;
	while (++i < (int)input.length && i - 3 < (int)dst.length)
	{
		if (input.arr[i] > 0)
			dst.arr[i - 3].record_ite.max_ite = input.arr[i];
		else
			dst.arr[i - 3].record_time.max_wait = -input.arr[i];
	}
	destroy_intarr(&input);
	return (dst);
}
