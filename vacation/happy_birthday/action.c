#include "happy_birthday.h"

void	*action_hbd_monitor(void *args)
{
	t_agent_arr	*src;
	size_t		i;
	bool		continue_loop;

	if (args == NULL)
		return (NULL);
	src = (t_agent_arr *)args;
	continue_loop = true;
	i = 0;
	while (continue_loop)
	{
		if (schrodinger_ite(&(src->arr[i].record_ite)) == false)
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

void	write_hbd_agent(t_agent *src, void *option)
{
	if (src == NULL || option != NULL)
		return ;
	ft_putnbr_fd(src->id, 1, "0123456789", 1);
	write(1, " is ", 4);
	ft_putnbr_fd(get_recordi_ite(&src->record_ite), 1, "0123456789", 1);
	write(1, " year old.\n", 11);
}

void	*action_hbd_agent(void *args)
{
	t_agent	*src;

	if (args == NULL)
		return (NULL);
	src = (t_agent *)args;
	ft_usleep(src->record_time.delay_first);
	while (get_recordb(&src->record_life) && schrodinger_ite(&(src->record_ite)))
	{
		write_agent(src, NULL, write_hbd_agent);
		set_recordi_ite(&src->record_ite);
	}
	return (NULL);
}
