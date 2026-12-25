#include "monk.h"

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

void	edit_monk(t_agent *dst, t_intarr *src)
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

static t_agent_arr	cleanup_create_agents_monk(
	t_agent_arr *dst, t_intarr *input, bool destroyaddon)
{
	destroy_intarr(input);
	if (destroyaddon)
		destroy_32_chakra(dst);
	return (destroy_agent_arr(dst));
}

/*
long long	ft_start_delay(t_philo *philo)
{
	t_table		*table;
	long long	s_t_e_philos;
	long long	order;
	long long	step;
	long long	delay;

	table = philo->table;
	if (table->philo_count == 1)
		return (0);
	if (table->philo_count % 2 == 0)
		return ((philo->id % 2 == 0) * table->eat_us);
	s_t_e_philos = table->philo_count / 2;
	order = ((philo->id - 1) * s_t_e_philos) % (table->philo_count);
	step = (table->eat_us + s_t_e_philos - 1) / s_t_e_philos;
	delay = order * step;
	return (delay);
}
*/

uint64_t	add_delay_lama(t_agent *dst, size_t length)
{
	uint64_t	order;
	uint64_t	step;

	if (!dst || length == 0 || length == 1)
		return (0);
	if (length % 2 == 0)
		return ((dst->id % 2 == 0) * dst->record_time.wait_in_lock);
	order = (uint64_t)(dst->id * length / 2) % length;
	step = (dst->record_time.wait_in_lock + length / 2 - 1) / (length / 2);
	return (order * step);
}

t_agent_arr	create_agents_monk(size_t length, const char **str)
{
	t_intarr	input;
	t_agent_arr	dst;
	int			i;

	input = create_intarr(length, str, true);
	if (input.arr == NULL || input.length < 4)
		return (cleanup_create_agents_monk(NULL, &input, false));
	dst = create_agents(length, str, NULL);
	if (dst.arr == NULL || dst.length == 0)
		return (cleanup_create_agents_monk(NULL, &input, false));
	i = -1;
	while (++i < (int)dst.length)
		edit_monk(&dst.arr[i], &input);
	destroy_intarr(&input);
	if (add_32nd_chakra(&dst) == false)
		return (destroy_agent_arr(&dst));
	if (!add_count_agent(&dst))
		return (cleanup_create_agents_monk(&dst, NULL, true));
	i = -1;
	while (++i < (int)dst.length)
		dst.arr[i].record_time.delay_first = add_delay_lama(
				dst.arr + i, dst.length);
	return (dst);
}
