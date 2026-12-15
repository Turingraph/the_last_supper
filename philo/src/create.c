#include "src.h"

t_agent	init_agent(int max_wait, int wait_active,
	int wait_inactive, int max_ite)
{
	t_agent	dst;

	dst.say_action = SAY_THINK;
	pthread_mutex_init(&dst.lock_alive, NULL);
	pthread_mutex_init(&dst.lock_time, NULL);
	pthread_mutex_init(&dst.lock_ite, NULL);
	pthread_mutex_init(&dst.lock_iseat, NULL);
	dst.alive = true;
	dst.record_ite.is_finite_ite = true;
	dst.record_ite.max_ite = (u_int64_t)max_ite;
	dst.record_time.max_wait = (u_int64_t)max_wait;
	dst.record_time.wait_active = (u_int64_t)wait_active;
	dst.record_time.wait_inactive = (u_int64_t)wait_inactive;
	return (dst);
}

void	destroy_fork_pairs(t_agent_arr *dst)
{
	int	i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0
		|| dst->arr[0].fork_pair.left == NULL)
		return ;
	i = -1;
	while (++i < (int)dst->length)
		pthread_mutex_destroy(dst->arr[i].fork_pair.left);
	free(dst->arr[0].fork_pair.left);
}

t_agent_arr	destroy_agent_arr(t_agent_arr *dst)
{
	t_agent_arr	out;

	out.arr = NULL;
	out.length = 0;
	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (out);
	if (dst->arr[0].lock_write != NULL)
	{
		pthread_mutex_destroy(dst->arr[0].lock_write);
		free(dst->arr[0].lock_write);
	}
	if (dst->arr[0].fork_pair.left != NULL)
		destroy_fork_pairs(dst);
	free(dst->arr);
	dst->arr = NULL;
	dst->length = 0;
	return (*dst);
}

bool	add_fork_pairs(t_agent_arr *dst)
{
	pthread_mutex_t	*lock_forks;
	int				i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (false);
	lock_forks = malloc_talk(sizeof(pthread_mutex_t) * dst->length, "add_fork_pairs\n");
	if (lock_forks == NULL)
		return (false);
	i = -1;
	while (++i < (int)dst->length)
	{
		dst->arr[i].fork_pair.left = lock_forks + i;
		dst->arr[i].fork_pair.right = lock_forks + (i + 1) % dst->length;
	}
	return (true);
}

t_agent_arr	create_agent_arr(t_intarr *src)
{
	t_agent_arr		dst;
	pthread_mutex_t	*lock_write;
	int				i;
	int				arg_last;

	if (src == NULL || src->arr == NULL || src->length < 4 || src->arr[0] < 1)
		return (destroy_agent_arr(NULL));
	dst.length = src->arr[0];
	dst.arr = malloc_talk(sizeof(t_agent) * src->arr[0], "create_agent_arr\n");
	if (dst.arr == NULL)
		return (destroy_agent_arr(NULL));
	lock_write = malloc_talk(sizeof(pthread_mutex_t), "create_agent_arr\n");
	if (lock_write == NULL)
		return (destroy_agent_arr(&dst));
	i = -1;
	while (++i < (int)dst.length)
	{
		arg_last = 0;
		if (src->length > 4)
			arg_last = src->arr[4];
		dst.arr[i] = init_agent(src->arr[1], src->arr[2], src->arr[3], arg_last);
		if (src->length < 5)
			dst.arr[i].record_ite.is_finite_ite = false;
	}
	if (add_fork_pairs(&dst) == false)
		return (destroy_agent_arr(&dst));
	return (dst);
}


t_agent_arr	create_agents(size_t length, const char **str)
{
	t_intarr	input;
	t_agent_arr	dst;

	input = create_intarr(length, str);
	if (input.arr == NULL || input.length < 4)
	{
		destroy_intarr(&input);
		return (destroy_agent_arr(NULL));
	}
	dst = create_agent_arr(&input);
	destroy_intarr(&input);
	return (dst);
}
