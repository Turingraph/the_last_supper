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

	if (mutex == NULL || src == NULL)
		return (false);
	pthread_mutex_lock(mutex);
	dst = *src;
	pthread_mutex_unlock(mutex);
	return (dst);
}

void	set_size_t(pthread_mutex_t *mutex, size_t *dst, size_t src)
{
	if (mutex == NULL || dst == NULL)
		return ;
	pthread_mutex_lock(mutex);
	*dst = src;
	pthread_mutex_unlock(mutex);
}

size_t	get_size_t(pthread_mutex_t *mutex, size_t *src)
{
	size_t	dst;

	if (mutex == NULL)
		return (false);
	pthread_mutex_lock(mutex);
	dst = *src;
	pthread_mutex_unlock(mutex);
	return (dst);
}
