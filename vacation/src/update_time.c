#include "src.h"

uint64_t	get_recordt_start(t_recordt *src)
{
	if (src == NULL)
		return (0);
	return (get_uint64(&src->start.lock, &src->start.state));
}

uint64_t	get_recordt_last(t_recordt *src)
{
	if (src == NULL)
		return (0);
	return (get_uint64(&src->last.lock, &src->last.state));
}

void	set_recordt_start(t_recordt *src)
{
	if (src == NULL)
		return ;
	set_uint64(&src->start.lock, &src->start.state, get_time());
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
	set_uint64(&src->last.lock, &src->last.state,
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
