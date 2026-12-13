#include "src/src.h"

int	pthagent_create(t_agent_arr *arr, pthread_t *pth)
{
	int	i;

	i = -1;
	while (++i < (int)arr->length)
	{
		if (pthread_create(pth + i, NULL, action_agent, arr->arr + i) != 0)
		{
			free(pth);
			return (destroy_agent_arr(arr).length + 3);
		}
	}
	if (pthread_create(pth + i, NULL, action_monitor, arr) != 0)
	{
		free(pth);
		return (destroy_agent_arr(arr).length + 4);
	}
	return (0);
}

bool	pthagent_join(t_agent_arr *arr, pthread_t *pth)
{
	int	i;

	i = -1;
	// while (++i < (int)arr->length)
	while (++i < (int)arr->length + 1)
	{
		if (0 != pthread_join(pth[i], NULL))
		{
			free(pth);
			destroy_agent_arr(arr);
			return (false);
		}
	}
	return (true);
}

/*
sizeof(size_t) 8
sizeof(bool) 1
sizeof(pthread_mutex_t) 40
sizeof(t_agent) 120
sizeof(t_agent_arr) 16
*/

void	write_sizeof(void)
{
	write(1, "sizeof(size_t) ", 15);
	ft_putnbr_fd(sizeof(size_t), 1, "0123456789", 1);
	write(1, "\n", 1);
	write(1, "sizeof(bool) ", 13);
	ft_putnbr_fd(sizeof(bool), 1, "0123456789", 1);
	write(1, "\n", 1);
	write(1, "sizeof(pthread_mutex_t) ", 24);
	ft_putnbr_fd(sizeof(pthread_mutex_t), 1, "0123456789", 1);
	write(1, "\n", 1);
	write(1, "sizeof(t_agent) ", 16);
	ft_putnbr_fd(sizeof(t_agent), 1, "0123456789", 1);
	write(1, "\n", 1);
	write(1, "sizeof(t_agent_arr) ", 20);
	ft_putnbr_fd(sizeof(t_agent_arr), 1, "0123456789", 1);
	write(1, "\n", 1);
}

int	main(int len, char **str)
{
	pthread_t	*pth;
	t_agent_arr	arr;
	int			errint;

	if (len < 3)
		return (0);
	arr = create_agents(len - 1, (const char **)(str + 1));
	if (arr.length == 0 || arr.arr == NULL)
		return (destroy_agent_arr(&arr).length + 1);
	pth = malloc(sizeof(pthread_t) * (arr.length + 1));
	if (pth == NULL)
		return (destroy_agent_arr(&arr).length + 2);
	errint = pthagent_create(&arr, pth);
	if (errint != 0)
		return (errint);
	if (pthagent_join(&arr, pth) == false)
		return (5);
	free(pth);
	destroy_agent_arr(&arr);
	return (0);
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/main.out 10 10 30
valgrind --tool=helgrind ./out/main.out 10 10 300
*/
