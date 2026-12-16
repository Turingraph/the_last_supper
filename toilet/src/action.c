#include "src.h"

void	set_all_agents_start(t_agent *agent, bool state)
{
	set_agent_alive(agent, state);
	set_need_skibidi(agent, state);
	set_recordt_start(agent);
}

size_t	set_all_agents_alive(t_agent_arr *dst,
	void (*set_agent)(t_agent *agent, bool state), bool state)
{
	int	i;

	if (dst == NULL || dst == NULL || dst->length == 0 || set_agent == NULL)
		return (0);
	i = -1;
	while (++i < (int)dst->length)
		set_agent(dst->arr + i, state);
	return (0);
}

void	*action_monitor(void *input)
{
	size_t		i;
	t_agent_arr	*lock;
	bool		alive;

	if (input == NULL)
		return (NULL);
	lock = (t_agent_arr *)input;
	alive = true;
	i = 0;
	while (i < lock->length && alive)
	{
		if (!schrodinger_ite(lock->arr + i)
			|| (!schrodinger_time(lock->arr + i)
				&& get_need_skibidi(lock->arr + i)))
		{
			alive = false;
			write_args_die(lock->arr + i);
			set_all_agents_alive(lock, set_agent_alive, false);
		}
		i = (i + 1) % lock->length;
	}
	return (NULL);
}

void	*action_reset(void *input)
{
	size_t		i;
	size_t		j;
	t_agent_arr	*lock;
	bool		alive;

	if (input == NULL)
		return (NULL);
	lock = (t_agent_arr *)input;
	alive = true;
	set_all_agents_alive(lock, set_all_agents_start, true);
	while (alive)
	{
		j = 0;
		i = 0;
		while (i < lock->length)
		{
			if (get_recordb(lock->arr + i) == false)
				alive = false;
			if (!get_need_skibidi(lock->arr + i))
				j += 1;
			i += 1;
		}
		if (j == lock->length)
			set_all_agents_alive(lock, set_all_agents_start, true);
	}
	return (NULL);
}

void	do_skibidi(t_agent *src)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	pthread_mutex_lock(src->lock_skibidi);
	pthread_mutex_lock(src->lock_write);
	if (!get_recordb(&src->life) || !get_need_skibidi(src))
	{
		pthread_mutex_unlock(src->lock_write);
		pthread_mutex_unlock(src->lock_skibidi);
		return ;
	}
	ft_putnbr_fd(src->id, 1, "0123456789", 1);
	write(1, ".\t", 2);
	ft_putnbr_fd(src->record_ite.ite, 1, "0123456789", 1);
	write(1, "th\t", 3);
	ft_putnbr_fd(get_time() - src->record_time.start, 1, "0123456789", 1);
	write(1, "\t< ", 3);
	ft_putnbr_fd(src->record_time.max_wait, 1, "0123456789", 1);
	write(1, "\n", 1);
	pthread_mutex_unlock(src->lock_write);
	set_bool(&src->lock_need_skibidi, &src->need_skibidi, false);
	ft_usleep(src->record_time.wait);
	set_recordi_ite(src);
	pthread_mutex_unlock(src->lock_skibidi);
}

void	*action_agent(void *input)
{
	t_agent		*agent;

	if (input == NULL)
		return (NULL);
	agent = (t_agent *)input;
	while (get_need_skibidi((t_agent *)agent) == false
		|| get_recordb((t_agent *)agent) == false)
		usleep(500);
	while (get_recordb((t_agent *)agent))
		do_skibidi(agent);
	return (NULL);
}
