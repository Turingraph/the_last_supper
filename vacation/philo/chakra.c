#include "philo.h"

bool	get_iseat(t_3rd_chakra *src)
{
	if (src == NULL)
		return (false);
	return (get_bool(&src->lock_iseat, &src->iseat));
}

void	set_iseat(t_3rd_chakra *src, bool state)
{
	if (src == NULL)
		return ;
	set_bool(&src->lock_iseat, &src->iseat, state);
}

void	concentrate_chakra(t_3rd_chakra *src, bool yinyang, bool breathin)
{
	if (src == NULL)
		return ;
	if (yinyang && breathin)
	{
		pthread_mutex_lock(src->fork_left);
		pthread_mutex_lock(src->fork_right);
	}
	if (yinyang && !breathin)
	{
		pthread_mutex_unlock(src->fork_left);
		pthread_mutex_unlock(src->fork_right);
	}
	if (!yinyang && breathin)
	{
		pthread_mutex_lock(src->fork_right);
		pthread_mutex_lock(src->fork_left);
	}
	if (!yinyang && !breathin)
	{
		pthread_mutex_unlock(src->fork_right);
		pthread_mutex_unlock(src->fork_left);
	}
}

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

void	write_args_action(t_agent *src, t_say_action act)
{
	if (src == NULL || src->lock_write == NULL)
		return ;
	pthread_mutex_lock(src->lock_write);
	if (get_recordb(&src->life) == true)
	{
		ft_putnbr_fd(get_time() - get_recordt_start(src), 1, "0123456789", 1);
		write(1, "\t", 1);
		ft_putnbr_fd(src->id, 1, "0123456789", 1);
		write_say_action(act, true);
	}
	pthread_mutex_unlock(src->lock_write);
}
