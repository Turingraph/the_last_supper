#include "philos.h"

t_count_agents	*create_count_agents(uint64_t max)
{
	t_count_agents	*dst;

	if (max == 0)
		return (NULL);
	dst = malloc(sizeof(t_count_agents));
	if (!dst)
		return (dst);
	pthread_mutex_init(&dst->lock, NULL);
	dst->ite = 0;
	dst->max = max;
	return (dst);
}

bool	add_count_agent(t_agent_arr *dst)
{
	int				i;
	t_count_agents	*counter;
	t_3rd_chakra	*chakra;

	if (!dst || !dst->arr || dst->length == 0
		|| !dst->arr[0].options)
		return (false);
	counter = create_count_agents((uint64_t)dst->length);
	if (!counter)
		return (false);
	i = -1;
	while (++i < (int)dst->length)
	{
		chakra = (t_3rd_chakra *)dst->arr[i].options;
		chakra->count_agents = counter;
	}
	return (true);
}

bool	schrodinger_count_agents(t_count_agents *src)
{
	if (!src
		|| get_uint64(&src->lock, &src->ite) == src->max)
		return (false);
	return (true);
}

void	set_count_agents(t_count_agents *src)
{
	if (!src)
		return ;
	add_uint64(&src->lock, &src->ite, 1);
}
