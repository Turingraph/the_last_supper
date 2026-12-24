#include "philos.h"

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
		write_philo_agent(src, SAY_FORK_RIGHT);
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
		write_philo_agent(src, SAY_FORK_LEFT);
	}
	if (!yinyang && !breathin)
	{
		pthread_mutex_unlock(forks->fork_right);
		pthread_mutex_unlock(forks->fork_left);
	}
}

bool	add_3rd_chakra(t_agent *dst,
	pthread_mutex_t *fork_left,
	pthread_mutex_t *fork_right)
{
	t_3rd_chakra	*chakra;

	if (dst == NULL || fork_left == NULL)
		return (false);
	chakra = malloc(sizeof(t_3rd_chakra));
	if (chakra == NULL)
		return (false);
	chakra->fork_left = fork_left;
	chakra->fork_right = fork_right;
	chakra->count_agents = NULL;
	dst->options = (void *)chakra;
	return (true);
}

bool	add_32nd_chakra(t_agent_arr *dst)
{
	int				i;
	pthread_mutex_t	*forks;
	pthread_mutex_t	*fork_right;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return (false);
	forks = malloc(sizeof(pthread_mutex_t) * dst->length);
	if (forks == NULL)
		return (false);
	i = -1;
	while (++i < (int)dst->length)
		pthread_mutex_init(forks + i, NULL);
	i = -1;
	while (++i < (int)dst->length)
	{
		fork_right = NULL;
		if (dst->length > 1)
			fork_right = forks + (i + 1) % dst->length;
		if (!add_3rd_chakra(dst->arr + i, forks + i, fork_right))
			return (destroy_32_chakra(dst));
	}
	return (true);
}
