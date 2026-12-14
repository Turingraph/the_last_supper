#include "src/src.h"

bool	pthagent_create(t_agent_arr *agent_arr, pthread_t *ptharr)
{
	int	i;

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
	if (pthread_create(ptharr + i, NULL,
			action_monitor, agent_arr) != 0)
	{
		free(ptharr);
		destroy_agent_arr(agent_arr);
		return (false);
	}
	// i += 1;
	// if (pthread_create(ptharr + i, NULL,
	// 		action_reset, agent_arr) != 0)
	// {
	// 	free(ptharr);
	// 	destroy_agent_arr(agent_arr);
	// 	return (false);
	// }
	return (true);
}

bool	pthagent_join(t_agent_arr *agent_arr, pthread_t *ptharr)
{
	int	i;

	i = -1;
	while (++i < (int)agent_arr->length + 1)//2)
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

int	main(int len, char **str)
{
	t_agent_arr	agent_arr;
	pthread_t	*ptharr;

	if (len < 4)
		return (0);
	agent_arr = create_agents((size_t)(len - 1), (const char **)(str + 1));
	if (agent_arr.arr == NULL || agent_arr.length == 0)
		return (1);
	ptharr = malloc(sizeof(pthread_t) * (agent_arr.length + 2));
	if (ptharr == NULL)
		return (destroy_agent_arr(&agent_arr).length + 2);
	if (pthagent_create(&agent_arr, ptharr) == false)
		return (3);
	if (pthagent_join(&agent_arr, ptharr) == false)
		return (4);
	free(ptharr);
	destroy_agent_arr(&agent_arr);
	return (0);
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/main.out 10 100 300
valgrind --tool=helgrind ./out/main.out 10 100 300
*/
