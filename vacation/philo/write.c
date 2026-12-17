#include "philo.h"

void	write_say_action(t_say_action src, bool newline)
{
	if (newline)
		write(1, " ", 1);
	if (src == SAY_DIE)
		write(1, "died", 4);
	if (src == SAY_EAT)
		write(1, "is eating", 9);
	if (src == SAY_FORK_LEFT)
		write(1, "has taken a left fork", 21);
	if (src == SAY_FORK_RIGHT)
		write(1, "has taken a right fork", 22);
	// if (src == SAY_FORK_LEFT || src == SAY_FORK_RIGHT)
		// write(1, "has taken a fork", 16);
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

	if (src == NULL)
		return ;
	ft_putnbr_fd(get_time() - get_recordt_start(&src->record_time),
					1, "0123456789", 1);
	write(1, "\t", 1);
	ft_putnbr_fd(src->id, 1, "0123456789", 1);
	write(1, "\t", 1);
	act = (t_say_action *)option;
	write_say_action(*act, true);
}

void	write_philo_agent(t_agent *src, t_say_action act)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	write_agent(src, &act, write_philo);
}

