#include "src.h"

void	set_bool(pthread_mutex_t *mutex, bool *dst, bool src)
{
	if (mutex == NULL || dst == NULL)
		return ;
	pthread_mutex_lock(mutex);
	*dst = src;
	pthread_mutex_unlock(mutex);
}

bool	get_bool(pthread_mutex_t *mutex, bool *src)
{
	bool	dst;

	if (mutex == NULL)
		return (false);
	pthread_mutex_lock(mutex);
	dst = *src;
	pthread_mutex_unlock(mutex);
	return (dst);
}

void	set_uint64(pthread_mutex_t *mutex, u_int64_t *dst, u_int64_t src)
{
	if (mutex == NULL || dst == NULL)
		return ;
	pthread_mutex_lock(mutex);
	*dst = src;
	pthread_mutex_unlock(mutex);
}

u_int64_t	get_uint64(pthread_mutex_t *mutex, u_int64_t *src)
{
	u_int64_t	dst;

	if (mutex == NULL)
		return (false);
	pthread_mutex_lock(mutex);
	dst = *src;
	pthread_mutex_unlock(mutex);
	return (dst);
}
