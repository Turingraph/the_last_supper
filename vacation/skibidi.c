#include "skibidi/skibidi.h"

int	main(int len, char **str)
{
	pthread_t			*ptharr;
	t_agent_arr			agent_arr;

	if (len < 2)
		return (1);
	agent_arr = create_agents_skibidi(len - 1, (const char **)(str + 1));
	if (agent_arr.length == 0 || agent_arr.arr == NULL)
		return (1);
	ptharr = malloc_talk(sizeof(pthread_t) * (agent_arr.length + 2),
		"skibidi.c");
	if (ptharr == NULL)
		return ((int)destroy_agent_ops(&agent_arr, destroy_skibidis).length + 2);
	if (!pthread_create_agents(&agent_arr, ptharr, action_skibidi_agent)
		|| !pthread_create_monitor(&agent_arr, ptharr,
					agent_arr.length + 1, action_skibidi_monitor)
		|| !pthread_create_monitor(&agent_arr, ptharr,
					agent_arr.length + 2, action_skibidi_reset)
		|| !pthread_join_agents(&agent_arr, ptharr, 2))
	{
		free(ptharr);
		return ((int)destroy_agent_ops(&agent_arr, destroy_skibidis).length + 3);
	}
	free(ptharr);
	return ((int)destroy_agent_ops(&agent_arr, destroy_skibidis).length);
}
