#include "jotaro.h"

void	*action_ora_monitor(void *args)
{
	t_agent_arr	*src;
	size_t		i;
	bool		continue_loop;

	if (args == NULL)
		return (NULL);
	src = (t_agent_arr *)args;
	turn_on_agent_arr(src);
	continue_loop = true;
	i = 0;
	while (continue_loop)
	{
		if (!schrodinger_ite(&(src->arr[i].record_ite))
			|| (get_recordb(&src->arr[i].turn_on)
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

void	write_ora_agent(t_agent *src, void *option)
{
	int	*wait;

	if (src == NULL || option == NULL)
		return ;
	ft_putnbr_fd(src->id, 1, "0123456789", 1);
	write(1, ".\t", 2);
	ft_putnbr_fd(get_recordi_ite(&src->record_ite), 1, "0123456789", 1);
	write(1, "th\t", 3);
	ft_putnbr_fd(get_time() - get_recordt_start(&src->record_time, false), 1, "0123456789", 1);
	write(1, "\t= ", 3);
	ft_putnbr_fd(get_recordt_last(&src->record_time), 1, "0123456789", 1);
	write(1, "\t+ ", 3);
	wait = (int *)(option);
	ft_putnbr_fd(*wait, 1, "0123456789", 1);
	write(1, "\n", 1);
}

void	*action_ora_agent(void *args)
{
	t_agent		*src;
	int			write_wait;
	int			wait_ite;

	if (args == NULL)
		return (NULL);
	src = (t_agent *)args;
	while (!get_recordb(&src->turn_on) && get_recordb(&src->record_life))
		usleep(500);
	ft_usleep(src->record_time.delay_first);
	write_wait = 0;
	while (get_recordb(&src->record_life)
		&& schrodinger_time(&src->record_time, false)
		&& schrodinger_ite(&(src->record_ite)))
	{
		wait_ite = (int)get_recordi_ite(&src->record_ite);
		if (wait_ite > 0)
			write_wait = wait_ite - 1;
		write_wait *= 100;
		write_agent(src, &write_wait, write_ora_agent);
		set_recordt_last(&src->record_time, false);
		ft_usleep(100 * wait_ite);
		set_recordi_ite(&src->record_ite);
	}
	return (NULL);
}

/*
https://www.pixelbabel.com/
*/