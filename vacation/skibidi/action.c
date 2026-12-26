#include "skibidi.h"

void	*action_skibidi_monitor(void *input)
{
	size_t		i;
	t_agent_arr	*src;
	bool		continue_loop;
	t_skibidi	*skibidi;

	if (input == NULL)
		return (NULL);
	src = (t_agent_arr *)input;
	continue_loop = true;
	i = 0;
	while (continue_loop)
	{
		skibidi = (t_skibidi *)src->arr->options;
		if (!schrodinger_ite(&src->arr[i].record_ite)
			|| (get_recordb(&src->arr[i].turn_on)
				&& get_skibidi_urge(skibidi)
				&& !schrodinger_time(&src->arr[i].record_time, true)))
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
	size_t		i;
	t_skibidi	*skibidi;

	if (src == NULL || src->arr == NULL || src->length == 0)
		return ;
	i = 0;
	while (i < src->length)
	{
		skibidi = (t_skibidi *)src->arr[i].options;
		set_recordt_last(&(src->arr[i].record_time), false);
		set_skibidi_urge(skibidi, true);
		i += 1;
	}
}

void	*action_skibidi_reset(void *input)
{
	size_t		i;
	size_t		j;
	t_agent_arr	*src;
	bool		continue_loop;
	t_skibidi	*skibidi;

	if (input == NULL)
		return (NULL);
	continue_loop = true;
	src = (t_agent_arr *)input;
	turn_on_agent_arr(src);
	while (continue_loop)
	{
		j = 0;
		i = 0;
		while (i < src->length)
		{
			skibidi = (t_skibidi *)src->arr[i].options;
			if (get_recordb(&src->arr[i].record_life) == false)
				continue_loop = false;
			if (!get_skibidi_urge(skibidi))
				j += 1;
			i += 1;
		}
		if (j == src->length)
			do_skibidi_reset(src);
	}
	return (NULL);
}

void	go_to_skibidi(t_agent *src)
{
	t_skibidi	*skibidi;

	if (src == NULL)
		return ;
	pthread_mutex_lock(((t_skibidi *)src->options)->lock_skibidi);
	write_agent(src, NULL, where_is_skibidi);
	skibidi = (t_skibidi *)src->options;
	set_skibidi_urge(skibidi, false);
	ft_usleep(src->record_time.wait_in_lock);
	set_recordi_ite(&src->record_ite);
	pthread_mutex_unlock(((t_skibidi *)src->options)->lock_skibidi);
	while (!get_skibidi_urge((t_skibidi *)src->options)
		&& get_recordb(&src->record_life))
		usleep(500);
}

void	*action_skibidi_agent(void *input)
{
	t_agent		*src;

	if (input == NULL)
		return (NULL);
	src = (t_agent *)input;
	while (!get_recordb(&src->turn_on) && get_recordb(&src->record_life))
		usleep(500);
	ft_usleep(src->record_time.delay_first);
	while (get_recordb(&src->record_life)
		&& schrodinger_time(&src->record_time, false)
		&& schrodinger_ite(&(src->record_ite)))
		go_to_skibidi(src);
	return (NULL);
}
