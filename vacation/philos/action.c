#include "philos.h"

bool	schrodinger_ite_all(t_agent_arr *src)
{
	size_t	i;
	size_t	j;

	if (src == NULL || src->arr == NULL || src->length == 0)
		return (false);
	i = 0;
	j = 0;
	while (i < src->length)
	{
		if (!schrodinger_ite(&(src->arr[i].record_ite)))
			j += 1;
		i += 1;
	}
	if (j == src->length)
		return (false);
	return (true);
}

static bool	memento_mori(t_agent_arr *src, size_t i)
{
	if (!src || !src->arr || src->length <= i)
		return (false);
	kill_agents_arr(src);
	if (schrodinger_ite_all(src) && !schrodinger_time(&src->arr[i].record_time))
		write_philo_agent(src->arr + i, SAY_DIE);
	return (false);
}

void	*action_philo_monitor(void *args)
{
	t_agent_arr		*src;
	size_t			i;
	bool			continue_loop;
	t_3rd_chakra	*chakra;

	if (args == NULL)
		return (NULL);
	src = (t_agent_arr *)args;
	turn_on_agent_arr(src);
	continue_loop = true;
	i = 0;
	while (continue_loop)
	{
		chakra = (t_3rd_chakra *)src->arr[i].options;
		if (!schrodinger_time(&(src->arr[i].record_time))
				|| !schrodinger_ite_all(src))
			continue_loop = memento_mori(src, i);
		if (src->length > 1)
			i = (i + 1) % src->length;
	}
	return (NULL);
}

void	*action_philo_agent(void *input)
{
	t_agent			*src;
	t_3rd_chakra	*chakra;

	if (input == NULL)
		return (NULL);
	src = (t_agent *)input;
	while (!get_recordb(&src->turn_on) && get_recordb(src->life))
		usleep(500);
	chakra = (t_3rd_chakra *)src->options;
	while (get_recordb(src->life))
	{
		write_philo_agent(src, SAY_THINK);
		concentrate_chakra(src, chakra, src->id % 2 == 0, true);
		set_recordt_last(&src->record_time);
		write_philo_agent(src, SAY_EAT);
		ft_usleep(src->record_time.wait_in_lock);
		set_recordi_ite(&src->record_ite);
		concentrate_chakra(src, chakra, src->id % 2 == 0, false);
		write_philo_agent(src, SAY_SLEEP);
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
	write_philo_agent(src, SAY_THINK);
	write_philo_agent(src, SAY_FORK_LEFT);
	while (get_recordb(src->life))
		usleep(100);
	return (NULL);
}
