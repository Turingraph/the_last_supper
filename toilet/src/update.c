#include"src.h"

void	set_bool(pthread_mutex_t *mutex, bool *dst, bool src)
{
	if (mutex == NULL || dst == NULL)
		return ;
	pthread_mutex_lock(mutex);
	*dst = src;
	pthread_mutex_unlock(mutex);
}

bool	get_bool(pthread_mutex_t *mutex, bool src)
{
	bool	dst;

	if (mutex == NULL)
		return (false);
	pthread_mutex_lock(mutex);
	dst = src;
	pthread_mutex_unlock(mutex);
	return (dst);
}

void	set_long(pthread_mutex_t *mutex, long *dst, long src)
{
	if (mutex == NULL || dst == NULL)
		return ;
	pthread_mutex_lock(mutex);
	*dst = src;
	pthread_mutex_unlock(mutex);
}

long	get_long(pthread_mutex_t *mutex, long src)
{
	long	dst;

	if (mutex == NULL)
		return (false);
	pthread_mutex_lock(mutex);
	dst = src;
	pthread_mutex_unlock(mutex);
	return (dst);
}

void	write_pthstr(pthread_mutex_t *mutex, const char *str, int fd)
{
	if (mutex == NULL || str == NULL)
		return (false);
	pthread_mutex_lock(mutex);
	write(fd, str, f_strlen(str));
	pthread_mutex_unlock(mutex);
}
