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
	free(dst->arr);
	dst->arr = NULL;
	dst->length = 0;
	return (*dst);
}

t_agent_arr	create_agent_arr(size_t length, size_t max_ite)
{
	int				i;
	t_agent_arr		dst;
	pthread_mutex_t	*lock_write;

	if (length < 1)
		return (destroy_agent_arr(NULL));
	lock_write = malloc(sizeof(pthread_mutex_t));
	if (lock_write == NULL)
		return (destroy_agent_arr(NULL));
	dst.length = length;
	dst.arr = malloc(sizeof(t_agent) * length);
	if (dst.arr == NULL)
		free(lock_write);
	if (dst.arr == NULL)
		return (destroy_agent_arr(NULL));
	pthread_mutex_init(lock_write, NULL);
	i = -1;
	while (++i < (int)length)
	{
		dst.arr[i].alive = true;
		dst.arr[i].id = (size_t)i;
		dst.arr[i].ite = 0;
		dst.arr[i].max_ite = max_ite;
		dst.arr[i].lock_write = lock_write;
		pthread_mutex_init(&dst.arr[i].lock_alive, NULL);
		pthread_mutex_init(&dst.arr[i].lock_ite, NULL);
	}
	return (dst);
}

int	f_abs(int x)
{
	if (x < 0)
		return (-x);
	return (x);
}

t_agent_arr	create_agents(size_t length, const char **str)
{
	t_intarr	input;
	t_agent_arr	dst;
	size_t		i;

	input = create_intarr(length, str);
	if (input.arr == NULL || input.length < 2)
	{
		destroy_intarr(&input);
		return (destroy_agent_arr(NULL));
	}
	dst = create_agent_arr((size_t)f_abs(input.arr[0]), (size_t)f_abs(input.arr[1]));
	i = 2;
	while (i - 2 < dst.length && i < input.length)
	{
		dst.arr[i - 2].max_ite = input.arr[i];
		i += 1;
	}
	destroy_intarr(&input);
	return (dst);
}
