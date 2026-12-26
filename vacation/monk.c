#include "monk/monk.h"

void	destroy_42_chakra(t_agent_arr *dst)
{
	destroy_32_chakra(dst);
}

int	main(int len, char **str)
{
	pthread_t			*ptharr;
	t_agent_arr			agent_arr;

	if (len < 2)
		return (1);
	agent_arr = create_agents_monk(len - 1, (const char **)(str + 1));
	if (agent_arr.length == 0 || agent_arr.arr == NULL)
		return (1);
	ptharr = malloc(sizeof(pthread_t) * (agent_arr.length + 1));
	if (ptharr == NULL)
		return ((int)destroy_agent_ops(&agent_arr, destroy_42_chakra).length + 2);
	if ((agent_arr.length == 1 && !pthread_create_agents(&agent_arr, ptharr, action_celibacy_agent))
		|| (agent_arr.length > 1 && !pthread_create_agents(&agent_arr, ptharr, action_monk_agent)))
		return (3);
	if (!pthread_create_monitor(&agent_arr, ptharr,
				0, action_monk_monitor))
		return (4);
	if (!pthread_join_agents(&agent_arr, ptharr, 1))
		return (5);
	free(ptharr);
	return ((int)destroy_agent_ops(&agent_arr, destroy_42_chakra).length);
}

/*
Note

odd die		: 00 / 20
odd live	: 00 / 30
even die	: 05 / 30
even live	: 10 / 40


*/

/*
 * initialize the sim structure to zero
 * parse and validate command-line arguments
 * initialize the sim
 *
./philo 1 800 200 200         # One monkopher should die (check)
./philo 5 800 200 200         # No one should die 
./philo 5 800 200 200 7       # Should stop after 7 meals
./philo 4 410 200 200         # No one should die
./philo 4 310 200 100         # One should die
./philo 5 900 295 100 10      # One should die, custom test

./out/philo.out 1 800 200 200         # One monkopher should die (check)
./out/philo.out 5 800 200 200         # No one should die 
./out/philo.out 5 800 200 200 7       # Should stop after 7 meals
./out/philo.out 4 410 200 200         # No one should die
./out/philo.out 4 310 200 100         # One should die
./out/philo.out 5 900 295 100 10      # One should die, custom test

valgrind --leak-check=full --show-leak-kinds=all ./out/philo.out 3 800 200 200

*/

/*
odd  live:  5 610 200 200 10
even die : 31 599 200 200 10


*/