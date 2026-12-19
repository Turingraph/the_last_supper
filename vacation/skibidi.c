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
	ptharr = malloc(sizeof(pthread_t) * (agent_arr.length + 2));
	if (ptharr == NULL)
		return ((int)destroy_agent_ops(&agent_arr, destroy_skibidis).length + 2);
	if (!pthread_create_agents(&agent_arr, ptharr, action_skibidi_agent))
		return (3);
	if (!pthread_create_monitor(&agent_arr, ptharr,
				0, action_skibidi_monitor))
		return (4);
	if (!pthread_create_monitor(&agent_arr, ptharr,
				1, action_skibidi_reset))
		return (5);
	if (!pthread_join_agents(&agent_arr, ptharr, 2))
		return (6);
	free(ptharr);
	return ((int)destroy_agent_ops(&agent_arr, destroy_skibidis).length);
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/skibidi.out 5 20 100005 200
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./out/skibidi.out 1 29 1005 200 400
valgrind --tool=helgrind ./out/skibidi.out 1 29 1005 200 400
*/
