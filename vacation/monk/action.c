#include "monk.h"

// bool	schrodinger_ite_all(t_agent_arr *src)
// {
// 	size_t	i;
// 	size_t	j;

// 	if (src == NULL || src->arr == NULL || src->length == 0)
// 		return (false);
// 	i = 0;
// 	j = 0;
// 	while (i < src->length)
// 	{
// 		if (!schrodinger_ite(&(src->arr[i].record_ite)))
// 			j += 1;
// 		i += 1;
// 	}
// 	if (j == src->length)
// 		return (false);
// 	return (true);
// }

static bool	memento_mori(t_agent_arr *src, size_t i,
	t_count_agents *count_agents)
{
	if (!src || !src->arr || src->length <= i)
		return (false);
	kill_agents_arr(src);
	if (schrodinger_count_agents(count_agents)
		&& !schrodinger_time(&src->arr[i].record_time, true))
		write_monk_agent(src->arr + i, SAY_DIE);
	return (false);
}

void	*action_monk_monitor(void *args)
{
	t_agent_arr		*src;
	size_t			i;
	bool			continue_loop;
	t_count_agents	*count_agents;

	if (args == NULL)
		return (NULL);
	src = (t_agent_arr *)args;
	turn_on_agent_arr(src);
	continue_loop = true;
	i = 0;
	count_agents = ((t_3rd_chakra *)src->arr[0].options)->count_agents;
	while (continue_loop)
	{
		if (!schrodinger_time(&src->arr[i].record_time, true)
			|| !schrodinger_count_agents(count_agents))
			continue_loop = memento_mori(src, i, count_agents);
		i = (i + 1) % src->length;
	}
	return (NULL);
}

void	*action_monk_agent(void *input)
{
	t_agent			*src;
	t_3rd_chakra	*chakra;
	bool			count_agent_state;
	bool			first;

	if (input == NULL)
		return (NULL);
	src = (t_agent *)input;
	while (!get_recordb(&src->turn_on) && get_recordb(src->life))
		usleep(500);
	chakra = (t_3rd_chakra *)src->options;
	count_agent_state = true;
	first = true;
	while (get_recordb(src->life))
	{
		write_monk_agent(src, SAY_THINK);
		if (first)
		{
			ft_usleep(src->record_time.delay_first);
			first = false;
		}
		concentrate_chakra(src, chakra, src->id % 2 == 0, true);
		if (schrodinger_time(&src->record_time, false))
			set_recordt_last(&src->record_time, false);
		write_monk_agent(src, SAY_EAT);
		ft_usleep(src->record_time.wait_in_lock);
		set_recordi_ite(&src->record_ite);
		if (count_agent_state && !schrodinger_ite(&src->record_ite))
		{
			set_count_agents(chakra->count_agents);
			count_agent_state = false;
		}
		concentrate_chakra(src, chakra, src->id % 2 == 0, false);
		write_monk_agent(src, SAY_SLEEP);
		ft_usleep(src->record_time.wait_out_lock);
	}
	return (NULL);
}

void	*action_celibacy_agent(void *input)
{
	t_agent			*src;

	if (input == NULL)
		return (NULL);
	src = (t_agent *)input;
	while (!get_recordb(&src->turn_on) && get_recordb(src->life))
		usleep(500);
	write_monk_agent(src, SAY_THINK);
	write_monk_agent(src, SAY_FORK_LEFT);
	while (get_recordb(src->life))
		usleep(100);
	return (NULL);
}
