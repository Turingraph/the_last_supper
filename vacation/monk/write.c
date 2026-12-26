#include "monk.h"

void	write_say_action(t_say_action src, bool newline)
{
	if (src == SAY_DIE)
		write(1, "died", 4);
	if (src == SAY_EAT)
		write(1, "is eating", 9);
	if (src == SAY_FORK_LEFT
		|| src == SAY_FORK_RIGHT)
		write(1, "has taken a fork", 16);
	if (src == SAY_SLEEP)
		write(1, "is sleeping", 11);
	if (src == SAY_THINK)
		write(1, "is thinking", 11);
	if (newline)
		write(1, "\n", 1);
}

void	write_philo(t_agent *src, void *option)
{
	t_say_action	*act;
	bool			monitor;

	if (src == NULL || option == NULL)
		return ;
	act = (t_say_action *)option;
	monitor = false;
	if (act == SAY_DIE)
		monitor = true;
	ft_putnbr_fd(get_time() - get_recordt_start(&src->record_time, monitor),
		1, "0123456789", 1);
	write(1, "\t", 1);
	ft_putnbr_fd(src->id, 1, "0123456789", 1);
	write(1, "\t", 1);
	write_say_action(*act, true);
}

void	write_monk_agent(t_agent *src, t_say_action act)
{
	if (src == NULL || src->record_write == NULL)
		return ;
	if (act != SAY_DIE)
		write_agent(src, &act, write_philo);
	else
	{
		pthread_mutex_lock(&src->record_write->lock);
		write_philo(src, &act);
		pthread_mutex_unlock(&src->record_write->lock);
	}
}

/*
void	write_monk_wait(t_agent *src, void *option)
{
	uint64_t	*output;

	if (src == NULL || option == NULL)
		return ;
	output = (uint64_t *)option;
	ft_putnbr_fd(get_time() - get_recordt_start(&src->record_time), 1, "0123456789", 1);
	write(1, "\t", 1);
	ft_putnbr_fd(src->id, 1, "0123456789", 1);
	write(1, "\tis waiting for ", 16);
	ft_putnbr_fd(*output, 1, "0123456789", 1);
	write(1, "\n", 1);
}
*/
