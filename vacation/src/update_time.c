#include "src.h"

// return (get_uint64(&src->lock_start, &src->start));

uint64_t	get_recordt_start(t_recordt *src)
{
	if (src == NULL)
		return (0);
	return (src->start);
}

uint64_t	get_recordt_last(t_recordt *src)
{
	if (src == NULL)
		return (0);
	return (get_uint64(&src->lock_last, &src->last));
}

// set_uint64(&src->lock_start, &src->start, get_time());

void	set_recordt_start(t_recordt *src)
{
	if (src == NULL)
		return ;
	src->start = get_time();
}

/**
 * get_time() - get_recordt_start(src) = last time
 * The reason I minus start because I want to reset
 * time record as 0s before start the similation.
 */
void	set_recordt_last(t_recordt *src)
{
	if (src == NULL)
		return ;
	set_uint64(&src->lock_last, &src->last,
		get_time() - get_recordt_start(src));
}

bool	schrodinger_time(t_recordt *src)
{
	uint64_t	out;

	if (src == NULL)
		return (false);
	out = get_recordt_last(src) + get_recordt_start(src);
	if (get_time() - out > src->max_wait)
		return (false);
	return (true);
}
