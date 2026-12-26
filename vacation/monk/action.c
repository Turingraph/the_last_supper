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
	if (schrodinger_count_agents(count_agents))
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

/*
Formula
*	P = E + S + T
Meaning
*	P = max_wait
*	E = wait in
*	S = wait out

Formula
*	P = N E / (N / 2)
Meaning
*	P = max_wait
*	E = wait in
*	N = Number of all agents
*	(N / 2) = number of all agents that have the available forks
*	N / (N / 2) = the discrete turns it takes
		such that all agents get the available food.

Implies that
*	E N / (N / 2) = E + S + T
*	T = E N / (N / 2) - E - S

Counter Example
*	P = 610
*	N = 5
*	E = 200
*	S = 200

Calculate Counter Example
*	T = E N / (N / 2) - E - S
*	T = E 5 / 2 - E - S
*	T = E 2 - E - S
*	T = 200 * 2 - 200 - S
*	T = 200 - S
*	T = 200 - 200
*	T = 0
*/

/*
uint64_t	get_thinking_time(uint64_t length, uint64_t wait_in,
	uint64_t wait_out)
{
	uint64_t	turns;

	turns = length / (length / 2);
	return (wait_in * turns - wait_in - wait_out);
}
*/

/*
Formula
*	P = E + S + T
*	T = P - E - S
Meaning
*	P = max_wait
*	E = wait in
*	S = wait out
*/

uint64_t get_thinking_time(uint64_t length,
    uint64_t wait_in, uint64_t wait_out)
{
    uint64_t capacity;
    uint64_t rounds;
    uint64_t cycle;

    capacity = length / 2;
    if (capacity == 0)
        return (0);

    rounds = length / capacity;
    if (length % capacity != 0)
        rounds++;

    if (wait_in > UINT64_MAX / rounds)
        return (UINT64_MAX);

    cycle = wait_in * rounds;
    if (cycle <= wait_out + wait_in)
        return (0);

    return (cycle - wait_in - wait_out);
}

		// else if (src->record_time.max_wait > src->record_time.wait_in_lock - src->record_time.wait_out_lock)
		// 	ft_usleep(src->record_time.max_wait - src->record_time.wait_in_lock - src->record_time.wait_out_lock);

		// else if (chakra->count_agents->max % 2 == 1
		// 	&& src->record_time.wait_in_lock >= chakra->count_agents->max / 2)
		// 	ft_usleep(src->record_time.wait_in_lock - chakra->count_agents->max / 2);
		// else if (chakra->count_agents->max % 2 == 1)
		// 	ft_usleep(src->record_time.wait_in_lock);

void	*action_monk_agent(void *input)
{
	t_agent			*src;
	t_3rd_chakra	*chakra;
	bool			count_agent_state;
	bool			first;

	if (input == NULL)
		return (NULL);
	src = (t_agent *)input;
	while (!get_recordb(&src->turn_on) && get_recordb(&src->record_life))
		usleep(500);
	chakra = (t_3rd_chakra *)src->options;
	count_agent_state = true;
	first = true;
	while (get_recordb(&src->record_life))
	{
		write_monk_agent(src, SAY_THINK);
		if (first)
		{
			ft_usleep(src->record_time.delay_first);
			first = false;
		}
		else if (chakra->count_agents->max % 2 == 1)
			ft_usleep(src->record_time.wait_in_lock);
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
	while (!get_recordb(&src->turn_on) && get_recordb(&src->record_life))
		usleep(500);
	write_monk_agent(src, SAY_THINK);
	write_monk_agent(src, SAY_FORK_LEFT);
	while (get_recordb(&src->record_life))
		usleep(100);
	return (NULL);
}
