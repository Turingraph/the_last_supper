#include "src.h"

void	*action_monitor(void *arg)
{
	t_agent_arr	*src;
	size_t		i;
	bool		alive;

	if (arg == NULL)
		return (NULL);
	alive = true;
	src = (t_agent_arr *)arg;
	i = 0;
	while (alive)
	{
		if (get_agent_ite(src->arr + i) >= src->arr[i].max_ite)
		{
			alive = false;
			write_args_die(src->arr + i);
			i = 0;
			while (i < src->length)
			{
				kill_agent(src->arr + i);
				i += 1;
			}
		}
		if (src->length > 1)
			i = (i + 1) % src->length;
	}
	return (NULL);
}

void	*action_agent(void *arg)
{
	t_agent	*input;

	if (arg == NULL)
		return (NULL);
	input = (t_agent *)arg;
	while (get_agent_alive(input) && get_agent_ite(input) < input->max_ite)
	{
		write_args_hbd(input);
		age_agent(input);
	}
	return (NULL);
}
