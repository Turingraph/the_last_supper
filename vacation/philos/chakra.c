#include "philos.h"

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

void	concentrate_chakra(t_agent *src, t_3rd_chakra *forks,
	bool yinyang, bool breathin)
{
	if (!src || !forks || !forks->fork_left || !forks->fork_right)
		return ;
	if (yinyang && breathin)
	{
		pthread_mutex_lock(forks->fork_left);
		write_philo_agent(src, SAY_FORK_LEFT);
		pthread_mutex_lock(forks->fork_right);
	}
	if (yinyang && !breathin)
	{
		pthread_mutex_unlock(forks->fork_left);
		pthread_mutex_unlock(forks->fork_right);
	}
	if (!yinyang && breathin)
	{
		pthread_mutex_lock(forks->fork_right);
		write_philo_agent(src, SAY_FORK_RIGHT);
		pthread_mutex_lock(forks->fork_left);
	}
	if (!yinyang && !breathin)
	{
		pthread_mutex_unlock(forks->fork_right);
		pthread_mutex_unlock(forks->fork_left);
	}
}

/*
void	concentrate_chakra(t_agent *src, t_3rd_chakra *forks,
	bool yinyang, bool breathin)
{
	uint64_t	start;
	uint64_t	last;

	if (!src || !forks || !forks->fork_left || !forks->fork_right)
		return ;
	if (yinyang && breathin)
	{
		pthread_mutex_lock(forks->fork_left);
		start = get_time();
		write_philo_agent(src, SAY_FORK_LEFT);
		pthread_mutex_lock(forks->fork_right);
		last = get_time() - start;
		write_agent(src, &last, write_philo_wait);
	}
	if (yinyang && !breathin)
	{
		pthread_mutex_unlock(forks->fork_left);
		start = get_time();
		pthread_mutex_unlock(forks->fork_right);
		last = get_time() - start;
		write_agent(src, &last, write_philo_wait);
	}
	if (!yinyang && breathin)
	{
		pthread_mutex_lock(forks->fork_right);
		write_philo_agent(src, SAY_FORK_RIGHT);
		pthread_mutex_lock(forks->fork_left);
	}
	if (!yinyang && !breathin)
	{
		pthread_mutex_unlock(forks->fork_right);
		pthread_mutex_unlock(forks->fork_left);
	}
}
*/
