#include "src/src.h"

bool	pthagent_create(t_agents_arr *agents_arr, pthread_t *ptharr)
{
	int	i;

	i = -1;
	while (++i < (int)agents_arr->length)
	{
		if (0 != pthread_create(ptharr + i,
				NULL, action_agent, agents_arr->arr + i))
		{
			free(ptharr);
			destroy_agents_arr(agents_arr);
			return (false);
		}
	}
	if (pthread_create(ptharr + i, NULL,
			action_lock, agents_arr->arr[0].lock) != 0)
	{
		free(ptharr);
		destroy_agents_arr(agents_arr);
		return (false);
	}
	return (true);
}

bool	pthagent_join(t_agents_arr *agents_arr, pthread_t *ptharr)
{
	int	i;

	i = -1;
	while (++i < (int)agents_arr->length + 1)
	{
		if (0 != pthread_join(ptharr[i], NULL))
		{
			free(ptharr);
			destroy_agents_arr(agents_arr);
			return (false);
		}
	}
	return (true);
}

int	main(int len, char **str)
{
	t_agents_arr	agents_arr;
	pthread_t		*ptharr;

	if (len < 4)
		return (0);
	agents_arr = create_agents((size_t)(len - 1), (const char **)(str + 1));
	if (agents_arr.arr == NULL || agents_arr.length == 0)
		return (1);
	ptharr = malloc(sizeof(pthread_t) * (agents_arr.length + 1));
	if (ptharr == NULL)
		return (destroy_agents_arr(&agents_arr).length + 2);
	if (pthagent_create(&agents_arr, ptharr) == false)
		return (3);
	if (pthagent_join(&agents_arr, ptharr) == false)
		return (4);
	free(ptharr);
	destroy_agents_arr(&agents_arr);
	return (0);
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/main.out 10 100 300
valgrind --tool=helgrind ./out/main.out 10 100 300
*/