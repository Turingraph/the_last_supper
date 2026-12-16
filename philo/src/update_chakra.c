#include "src.h"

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
