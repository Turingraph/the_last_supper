#include "skibidi.h"

void	*action_skibidi_monitor(void *input)
{
	size_t		i;
	t_agent_arr	*src;
	bool		continue_loop;

	if (input == NULL)
		return (NULL);
	src = (t_agent_arr *)input;
	continue_loop = true;
	i = 0;
	while (continue_loop)
	{
		if (!schrodinger_ite(src->arr + i)
			|| (!schrodinger_time(src->arr + i)
				&& get_skibidi_urge(src->arr + i)))
		{
			continue_loop = false;
			write_agent(src->arr + i, NULL, write_default_die);
			kill_agents_arr(src);
		}
		if (src->length > 1)
			i = (i + 1) % src->length;
	}
	return (NULL);
}

void	do_skibidi_reset(t_agent_arr *src)
{
	int	i;

	if (src == NULL || src->arr == NULL || src->length == 0)
		return ;
	i = -1;
	while (++i < (int)src->length)
	{
		set_recordt_last(&src->arr[i].record_time);
		set_skibidi_urge((t_skibidi *)src->arr[i].options, true);
	}
}

void	*action_skibidi_reset(void *input)
{
	int			i;
	size_t		j;
	t_agent_arr	*src;
	bool		continue_loop;

	if (input == NULL)
		return (NULL);
	continue_loop = true;
	src = (t_agent_arr *)input;
	turn_on_agent_arr(src);
	while (continue_loop)
	{
		j = 0;
		i = -1;
		while (++i < (int)src->length)
		{
			if (get_recordb(src->arr + i) == false)
				continue_loop = false;
			if (!get_need_skibidi(src->arr + i))
				j += 1;
		}
		if (j == src->length)
			do_skibidi_reset(src);
	}
	return (NULL);
}

void	go_to_skibidi(t_agent *src)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	pthread_mutex_lock(((t_skibidi *)src->options)->lock_skibidi);
	write_agent(src, NULL, where_is_skibidi);
	set_skibidi_urge(src, false);
	ft_usleep(src->record_time.wait_in_lock);
	set_recordi_ite(&src->record_ite);
	pthread_mutex_unlock(((t_skibidi *)src->options)->lock_skibidi);
	while (!get_skibidi_urge((t_skibidi *)src->options)
		&& get_recordb(&src->life))
		usleep(500);
}

void	*action_skibidi_agent(void *input)
{
	t_agent		*src;

	if (input == NULL)
		return (NULL);
	src = (t_agent *)input;
	while (!get_recordb(&src->turn_on) && get_recordb(&src->life))
		usleep(500);
	while (get_recordb(&src->life))
		go_to_skibidi(src);
	return (NULL);
}
