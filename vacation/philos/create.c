#include "philos.h"

bool	destroy_32_chakra(t_agent_arr *dst)
{
	pthread_mutex_t	*forks;
	int				i;

	if (dst == NULL || dst->arr == NULL
		|| dst->length == 0 || dst->arr[0].options == NULL)
		return (false);
	forks = ((t_3rd_chakra *)dst->arr[0].options)->fork_left;
	if (forks != NULL)
	{
		i = -1;
		while (++i < (int)dst->length)
			pthread_mutex_destroy(forks + i);
		free(forks);
	}
	if (!((t_3rd_chakra *)dst->arr[0].options)->count_agents)
		pthread_mutex_destroy(
			&((t_3rd_chakra *)dst->arr[0].options)->count_agents->lock);
	free(((t_3rd_chakra *)dst->arr[0].options)->count_agents);
	i = -1;
	while (++i < (int)dst->length)
	{
		free(dst->arr[i].options);
		dst->arr[i].options = NULL;
	}
	return (false);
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

static t_agent_arr	cleanup_create_agents_philo(
	t_agent_arr *dst, t_intarr *input, bool destroyaddon)
{
	destroy_intarr(input);
	if (destroyaddon)
		destroy_32_chakra(dst);
	return (destroy_agent_arr(dst));
}

t_agent_arr	create_agents_philo(size_t length, const char **str)
{
	t_intarr	input;
	t_agent_arr	dst;
	int			i;

	input = create_intarr(length, str, true);
	if (input.arr == NULL || input.length < 4)
		return (cleanup_create_agents_philo(NULL, &input, false));
	dst = create_agents(length, str, NULL);
	if (dst.arr == NULL || dst.length == 0)
		return (cleanup_create_agents_philo(NULL, &input, false));
	i = -1;
	while (++i < (int)dst.length)
		edit_philo(&dst.arr[i], &input);
	destroy_intarr(&input);
	if (add_32nd_chakra(&dst) == false)
		return (destroy_agent_arr(&dst));
	if (!add_count_agent(&dst))
		return (cleanup_create_agents_philo(&dst, NULL, true));
	return (dst);
}
