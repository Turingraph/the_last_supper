#include "src.h"

u_int64_t	get_time_start(t_agent *src)
{
	if (src == NULL)
		return (0);
	return (get_uint64(&src->lock_time, &src->record_time.start));
}

u_int64_t	get_time_last(t_agent *src)
{
	if (src == NULL)
		return (0);
	return (get_uint64(&src->lock_time, &src->record_time.last));
}

void	set_time_start(t_agent *dst)
{
	if (dst == NULL)
		return ;
	set_uint64(&dst->lock_time, &dst->record_time.start, get_time());
}

void	set_time_last(t_agent *dst)
{
	if (dst == NULL)
		return ;
	set_uint64(&dst->lock_time, &dst->record_time.last,
		get_time() - dst->record_time.start);
}

bool	schrodinger_time(t_agent *agent)
{
	u_int64_t	out;

	if (agent == NULL)
		return (false);
	out = get_time() - get_time_start(agent) - get_time_last(agent);
	if (out < agent->record_time.max_wait)
		return (true);
	return (false);
}
