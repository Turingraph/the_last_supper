#include "src.h"

void	set_all_agents_alive(t_agent_arr *dst,
	bool state, void (*set_agent)(t_agent *agent))
{
	int	i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return ;
	i = -1;
	while (++i < (int)dst->length)
	{
		if (set_agent)
			set_agent(dst->arr + i);
		set_agent_alive(dst->arr + i, state);
	}
}

void	*action_monitor(void *input)
{
	size_t	i;
	t_agent_arr	*lock;
	bool	alive;

	if (input == NULL)
		return (NULL);
	lock = (t_agent_arr *)input;
	alive = true;
	set_all_agents_alive(lock, true, set_time_start);
	i = 0;
	while (i < lock->length && alive)
	{
		if (!schrodinger_ite((t_agent *)lock->arr + i)
			|| !schrodinger_time((t_agent *)lock->arr + i))
		{
			alive = false;
			write_args_die((t_agent *)lock->arr + i);
			set_all_agents_alive(lock, false, NULL);
		}
		i = (i + 1) % lock->length;
	}
	return (NULL);
}

void	*action_agent(void *input)
{
	t_agent		*agent;
	u_int64_t	write_wait;

	if (input == NULL)
		return (NULL);
	agent = (t_agent *)input;
	while (schrodinger_alive((t_agent *)agent) == false)
		usleep(500);
	write_wait = 0;
	while (schrodinger_alive((t_agent *)agent))
	{
		if (get_agent_ite((t_agent *)agent) > 0)
			write_wait = get_agent_ite((t_agent *)agent) - (u_int64_t)1;
		write_wait *= 10;
		write_args_hbd((t_agent *)agent,
			get_agent_ite((t_agent *)agent), write_wait);
		set_time_last(agent);
		usleep(10000 * get_agent_ite((t_agent *)agent));
		set_agent_ite(agent);
	}
	return (NULL);
}
