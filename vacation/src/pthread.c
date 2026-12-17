#include "src.h"

bool	pthread_create_agents(t_agent_arr *agent_arr, pthread_t *ptharr,
	void *(action_agent)(void *src))
{
	size_t	i;

	if (action_agent == NULL
		|| agent_arr == NULL || ptharr == NULL)
	{
		free(ptharr);
		destroy_agent_arr(agent_arr);
		return (false);
	}
	i = 0;
	while (i < agent_arr->length)
	{
		if (0 != pthread_create(ptharr + i,
				NULL, action_agent, agent_arr->arr + i))
		{
			free(ptharr);
			destroy_agent_arr(agent_arr);
			return (false);
		}
		i += 1;
	}
	return (true);
}

bool	pthread_create_monitor(t_agent_arr *agent_arr, pthread_t *ptharr,
	size_t other_thread, void *(action_monitor)(void *src))
{
	if (ptharr == NULL || agent_arr == NULL)
	{
		free(ptharr);
		destroy_agent_arr(agent_arr);
		return (false);
	}
	if (action_monitor && pthread_create(
			ptharr + agent_arr->length + other_thread, NULL,
			action_monitor, agent_arr) != 0)
	{
		free(ptharr);
		destroy_agent_arr(agent_arr);
		return (false);
	}
	return (true);
}

bool	pthread_join_agents(t_agent_arr *agent_arr,
	pthread_t *ptharr, size_t other_threads)
{
	size_t	i;
	int		out;

	if (agent_arr == NULL || ptharr == NULL)
	{
		free(ptharr);
		destroy_agent_arr(agent_arr);
		return (false);
	}
	i = 0;
	while (i < agent_arr->length + other_threads)
	{
		out = pthread_join(ptharr[i], NULL);
		if (0 != out)
		{
			write(1, "Thread No. ", 11);
			ft_putnbr_fd((int)i, 1, "0123456789", 1);
			write(1, "-th has ", 8);
			ft_putnbr_fd((int)out, 1, "0123456789", 1);
			write(1, " related issues.\n", 17);
			free(ptharr);
			destroy_agent_arr(agent_arr);
			return (false);
		}
		i += 1;
	}
	return (true);
}

void	edit_agent(t_agent *dst, uint64_t option)
{
	if (dst == NULL)
		return ;
	if (option % 2 == 1)
		dst->record_time.max_wait = option;
	else
		dst->record_ite.max_ite = option;
}

int	pthread_main(int len, const char **str,
	void *(action_agent)(void *src), void *(action_monitor)(void *src))
{
	pthread_t			*ptharr;
	t_agent_arr			agent_arr;

	if (action_agent == NULL)
		return (0);
	agent_arr = create_agents(len, str, edit_agent);
	if (agent_arr.length == 0 || agent_arr.arr == NULL)
		return (1);
	ptharr = malloc(sizeof(pthread_t) * (agent_arr.length + 1));
	if (ptharr == NULL)
		return ((int)destroy_agent_arr(&agent_arr).length + 2);
	if (!pthread_create_agents(&agent_arr, ptharr, action_agent))
		return (3);
	if (!pthread_create_monitor(&agent_arr, ptharr,
				0, action_monitor))
		return (4);
	if ((action_monitor && !pthread_join_agents(&agent_arr, ptharr, 1))
		|| (!action_monitor && !pthread_join_agents(&agent_arr, ptharr, 0)))
		return (5);
	free(ptharr);
	return ((int)destroy_agent_arr(&agent_arr).length);
}
