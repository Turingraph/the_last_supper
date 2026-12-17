#include "src.h"

bool	pthread_create_agents(t_agent_arr *agent_arr, pthread_t *ptharr,
	void *(action_agent)(void *src))
{
	size_t	i;

	if (action_agent == NULL)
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
	size_t pth_index, void *(action_monitor)(void *src))
{
	if (action_monitor == NULL)
	{
		free(ptharr);
		destroy_agent_arr(agent_arr);
		return (false);
	}
	if (pthread_create(ptharr + pth_index, NULL,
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

	i = 0;
	while (i < agent_arr->length + other_threads)
	{
		if (0 != pthread_join(ptharr[i], NULL))
		{
			free(ptharr);
			destroy_agent_arr(agent_arr);
			return (false);
		}
		i += 1;
	}
	return (true);
}

int	pthread_main(int len, const char **str,
	void *(action_agent)(void *src), void *(action_monitor)(void *src))
{
	pthread_t			*ptharr;
	t_agent_arr			agent_arr;

	agent_arr = create_agents(len, str, NULL);
	if (agent_arr.length == 0 || agent_arr.arr == NULL)
		return (1);
	ptharr = malloc_talk(sizeof(pthread_t) * (agent_arr.length + 1),
		"pthread_main.c");
	if (ptharr == NULL)
		return ((int)destroy_agent_arr(&agent_arr).length + 2);
	if (!pthread_create_agents(&agent_arr, ptharr, action_agent)
		|| !pthread_create_monitor(&agent_arr, ptharr,
					agent_arr.length + 1, action_monitor)
		|| !pthread_join_agents(&agent_arr, ptharr, 1))
	{
		free(ptharr);
		return ((int)destroy_agent_arr(&agent_arr).length + 3);
	}
	free(ptharr);
	return ((int)destroy_agent_arr(&agent_arr).length);
}
