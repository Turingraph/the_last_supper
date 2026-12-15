#include "src.h"

/*

void	set_all_agents_start(t_agent *agent, bool state)
{
	set_agent_alive(agent, state);
	set_time_start(agent);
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
	set_all_agents_alive(lock, set_all_agents_start, true);
	alive = true;
	i = 0;
	while (i < lock->length && alive)
	{
		if (!schrodinger_ite(lock->arr + i)
			|| (!schrodinger_time(lock->arr + i)
				&& get_iseat(lock->arr + i) == false))
		{
			alive = false;
			write_args_action(lock->arr + i, SAY_DIE);
			set_all_agents_alive(lock, set_agent_alive, false);
		}
		i = (i + 1) % lock->length;
	}
	return (NULL);
}

void	action_lock_fork(t_agent *src, bool lock)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	if (src->id % 2 == 0 && lock)
	{
		pthread_mutex_lock(src->fork_pair.left);
		write_args_action(src, SAY_FORK_LEFT);
		pthread_mutex_lock(src->fork_pair.right);
		write_args_action(src, SAY_FORK_RIGHT);
	}
	if (src->id % 2 == 1 && lock)
	{
		pthread_mutex_lock(src->fork_pair.right);
		write_args_action(src, SAY_FORK_RIGHT);
		pthread_mutex_lock(src->fork_pair.left);
		write_args_action(src, SAY_FORK_LEFT);
	}
	if (src->id % 2 == 0 && !lock)
	{
		pthread_mutex_unlock(src->fork_pair.left);
		pthread_mutex_unlock(src->fork_pair.right);
	}
	if (src->id % 2 == 1 && !lock)
	{
		pthread_mutex_unlock(src->fork_pair.right);
		pthread_mutex_unlock(src->fork_pair.left);
	}
}

void	*action_agent(void *input)
{
	t_agent		*agent;

	if (input == NULL)
		return (NULL);
	agent = (t_agent *)input;
	while (schrodinger_alive((t_agent *)agent) == false)
		usleep(500);
	while (schrodinger_alive((t_agent *)agent))
	{
		write_args_action(agent, SAY_THINK);
		action_lock_fork(agent, true);
		set_iseat(agent, true);
		write_args_action(agent, SAY_EAT);
		ft_usleep(agent->record_time.wait_active);
		set_time_last(agent);
		set_iseat(agent, false);
		action_lock_fork(agent, false);
		write_args_action(agent, SAY_SLEEP);
		ft_usleep(agent->record_time.wait_inactive);
		set_agent_ite(agent);
	}
	return (NULL);
}

*/

void	write_args_hbd(t_agent *src)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	pthread_mutex_lock(src->lock_write);
	if (schrodinger_alive(src) == true)
	{
		ft_putnbr_fd(src->id, 1, "0123456789", 1);
		write(1, ".\t", 2);
		ft_putnbr_fd(src->record_ite.ite, 1, "0123456789", 1);
		write(1, "-th\tbirth day\n", 14);
	}
	pthread_mutex_unlock(src->lock_write);
}

void	write_args_die(t_agent *src)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	pthread_mutex_lock(src->lock_write);
	if (schrodinger_alive(src) == true)
	{
		ft_putnbr_fd(src->id, 1, "0123456789", 1);
		write(1, ".\tis die at age ", 16);
		ft_putnbr_fd(src->record_ite.ite, 1, "0123456789", 1);
		write(1, " year old\n", 10);
	}
	pthread_mutex_unlock(src->lock_write);
}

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
		if (schrodinger_ite(src->arr + i) == false)
		{
			alive = false;
			write_args_die(src->arr + i);
			i = 0;
			while (i < src->length)
			{
				set_agent_alive(src->arr + i, false);
				i += 1;
			}
		}
		if (src->length > 1)
			i = (i + 1) % src->length;
	}
	return (NULL);
}

/*
Fix Dead lock
*/

void	*action_agent(void *arg)
{
	t_agent	*input;

	if (arg == NULL)
		return (NULL);
	input = (t_agent *)arg;
	while (schrodinger_alive(input) && schrodinger_ite(input))
	{
		write_args_hbd(input);
		set_agent_ite(input);
	}
	return (NULL);
}
