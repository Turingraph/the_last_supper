#include "src.h"

/*
size_t	set_all_agents_alive(t_agent_arr *dst,
	bool state, bool reset)
{
	int	i;

	if (dst == NULL || dst == NULL || dst->length == 0)
		return (0);
	i = -1;
	while (++i < (int)dst->length)
	{
		if (reset)
		{
			set_need_toilet(dst->arr + i, true);
			set_time_start(dst->arr + i);
		}
		set_agent_alive(dst->arr + i, state);
	}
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
				&& get_need_toilet(lock->arr + i)))
		{
			alive = false;
			write_args_die(lock->arr + i);
			set_all_agents_alive(lock, false, false);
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
	set_all_agents_alive(lock, true, true);
	while (alive)
	{
		j = 0;
		i = 0;
		while (i < lock->length)
		{
			if (schrodinger_alive(lock->arr + i) == false)
				alive = false;
			if (get_need_toilet(lock->arr + i))
				j += 1;
			i += 1;
		}
		if (j == lock->length)
			set_all_agents_alive(lock, true, true);
	}
	return (NULL);
}

void	do_toilet(t_agent *src)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	if (!schrodinger_alive(src) || !get_need_toilet(src))
		return ;
	pthread_mutex_lock(src->lock_toilet);
	pthread_mutex_lock(src->lock_write);
	ft_putnbr_fd(src->id, 1, "0123456789", 1);
	write(1, ".\t", 2);
	ft_putnbr_fd(src->record_ite.ite, 1, "0123456789", 1);
	write(1, "th\t", 3);
	ft_putnbr_fd(get_time() - src->record_time.start, 1, "0123456789", 1);
	write(1, "\t< ", 3);
	ft_putnbr_fd(src->record_time.wait, 1, "0123456789", 1);
	write(1, "\n", 1);
	pthread_mutex_unlock(src->lock_write);
	usleep(src->record_time.wait);
	set_bool(&src->lock_need_toilet, &src->need_toilet, false);
	set_agent_ite(src);
	pthread_mutex_unlock(src->lock_toilet);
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
		do_toilet(agent);
	return (NULL);
}
*/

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
		if (!schrodinger_ite((t_agent *)lock->arr + i))
		{
			alive = false;
			write_args_die((t_agent *)lock->arr + i);
			set_all_agents_alive(lock, false, NULL);
		}
		i = (i + 1) % lock->length;
	}
	return (NULL);
}

void	write_args_hbd(t_agent *src, size_t ith)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	pthread_mutex_lock(src->lock_write);
	if (schrodinger_alive(src))
	{
		ft_putnbr_fd(src->id, 1, "0123456789", 1);
		write(1, ".\t", 2);
		ft_putnbr_fd(ith, 1, "0123456789", 1);
		write(1, "th\t", 3);
		ft_putnbr_fd(get_time() - src->record_time.start, 1, "0123456789", 1);
		// write(1, "\t= ", 3);
		// ft_putnbr_fd(src->record_time.last, 1, "0123456789", 1);
		// write(1, "\t+ ", 3);
		// ft_putnbr_fd(wait, 1, "0123456789", 1);
		write(1, "\n", 1);
	}
	pthread_mutex_unlock(src->lock_write);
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
		write_args_hbd((t_agent *)agent,
			get_agent_ite((t_agent *)agent));
		set_agent_ite(agent);
	}
	return (NULL);
}

/*
To Do Now
1.	fix toilet sim based on this current code.
2.	make it able to go to toilet in usleep(agent->wait)
	and reset it accordingly.
3.	implement the Philo42.
*/
