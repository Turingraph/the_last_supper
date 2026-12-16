#include "src.h"

bool	pthread_create_agents(t_agent_arr *agent_arr, pthread_t *ptharr,
	void *(action_agent)(void *src))
{
	int	i;

	if (action_agent == NULL)
	{
		free(ptharr);
		destroy_agent_arr(agent_arr);
		return (false);
	}
	i = -1;
	while (++i < (int)agent_arr->length)
	{
		if (0 != pthread_create(ptharr + i,
				NULL, action_agent, agent_arr->arr + i))
		{
			free(ptharr);
			destroy_agent_arr(agent_arr);
			return (false);
		}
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
	int	i;

	i = -1;
	while (++i < (int)agent_arr->length + other_threads)
	{
		if (0 != pthread_join(ptharr[i], NULL))
		{
			free(ptharr);
			destroy_agent_arr(agent_arr);
			return (false);
		}
	}
	return (true);
}
