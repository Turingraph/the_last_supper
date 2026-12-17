#include "philo/philo.h"

int	main(int len, const char **str)
{
	pthread_t			*ptharr;
	t_agent_arr			agent_arr;

	if (len < 4)
		return (1);
	agent_arr = create_agents_philo(len - 1, (const char **)(str + 1));
	if (agent_arr.length == 0 || agent_arr.arr == NULL)
		return (1);
	ptharr = malloc_talk(sizeof(pthread_t) * (agent_arr.length + 1),
		"pthread_main.c");
	if (ptharr == NULL)
		return ((int)destroy_agent_ops(&agent_arr, destroy_32nd_chakra).length + 2);
	if (!pthread_create_agents(&agent_arr, ptharr, action_philo_agent)
		|| !pthread_create_monitor(&agent_arr, ptharr,
					agent_arr.length + 1, action_philo_monitor)
		|| !pthread_join_agents(&agent_arr, ptharr, 1))
	{
		free(ptharr);
		return ((int)destroy_agent_ops(&agent_arr, destroy_32nd_chakra).length + 3);
	}
	free(ptharr);
	return ((int)destroy_agent_ops(&agent_arr, destroy_32nd_chakra).length);
}
