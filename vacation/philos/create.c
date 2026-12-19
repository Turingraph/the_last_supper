#include "philos.h"

void	destroy_32_chakra(t_agent_arr *dst)
{
	pthread_mutex_t	*forks;
	size_t			i;

	if (dst == NULL || dst->arr == NULL
		|| dst->length == 0 || dst->arr[0].options == NULL)
		return ;
	if (((t_3rd_chakra *)dst->arr[0].options)->fork_left != NULL)
	{
		forks = ((t_3rd_chakra *)dst->arr[0].options)->fork_left;
		i = 0;
		while (i < dst->length)
		{
			pthread_mutex_destroy(forks + i);
			i += 1;
		}
		free(forks);
	}
	i = 0;
	while (i < dst->length && dst->arr[i].options != NULL)
	{
		pthread_mutex_destroy(&((t_3rd_chakra *)dst->arr[i].options)->lock_iseat);
		free(dst->arr[i].options);
		dst->arr[i].options = NULL;
		i += 1;
	}
}

bool	add_3rd_chakra(t_agent *dst,
	pthread_mutex_t *fork_left, pthread_mutex_t *fork_right)
{
	t_3rd_chakra	*chakra;

	if (dst == NULL || fork_left == NULL)
		return (false);
	chakra = malloc(sizeof(t_3rd_chakra));
	if (chakra == NULL)
		return (false);
	pthread_mutex_init(&chakra->lock_iseat, NULL);
	chakra->iseat = false;
	chakra->fork_left = fork_left;
	chakra->fork_right = fork_right;
	dst->options = (void *)chakra;
	return (true);
}

bool	add_32nd_chakra(t_agent_arr *dst)
{
	size_t			i;
	pthread_mutex_t	*forks;
	pthread_mutex_t	*fork_right;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (false);
	forks = malloc(sizeof(pthread_mutex_t) * dst->length);
	if (forks == NULL)
		return (false);
	i = 0;
	while (i < dst->length)
	{
		pthread_mutex_init(forks + i, NULL);
		i += 1;
	}
	i = 0;
	while (i < dst->length)
	{
		fork_right = NULL;
		if (dst->length > 1)
			fork_right = forks + (i + 1) % dst->length;
		if (!add_3rd_chakra(dst->arr + i, forks + i, fork_right))
		{
			destroy_32_chakra(dst);
			return (false);
		}
		i += 1;
	}
	return (true);
}

void	edit_philo(t_agent *dst, t_intarr *src)
{
	if (dst == NULL || src == NULL || src->arr == NULL || src->length < 4)
		return ;
	dst->record_time.max_wait = (uint64_t)src->arr[1];
	dst->record_time.wait_in_lock = (uint64_t)src->arr[2];
	dst->record_time.wait_out_lock = (uint64_t)src->arr[3];
	if (src->length < 5)
		dst->record_ite.is_finite_ite = false;
	else
		dst->record_ite.max_ite = (uint64_t)src->arr[4];
}

t_agent_arr	create_agents_philo(size_t length, const char **str)
{
	t_intarr	input;
	t_agent_arr	dst;
	size_t		i;

	input = create_intarr(length, str, true);
	if (input.arr == NULL || input.length < 4)
	{
		destroy_intarr(&input);
		return (destroy_agent_arr(NULL));
	}
	dst = create_agents(length, str, NULL);
	if (dst.arr == NULL || dst.length == 0)
	{
		destroy_intarr(&input);
		return (destroy_agent_arr(NULL));
	}
	i = 0;
	while (i < dst.length)
	{
		edit_philo(&dst.arr[i], &input);
		i += 1;
	}
	destroy_intarr(&input);
	if (add_32nd_chakra(&dst) == false)
		return (destroy_agent_arr(&dst));
	return (dst);
}
