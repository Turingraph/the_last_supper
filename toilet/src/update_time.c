#include "src.h"

uint64_t	get_recordt_start(t_agent *src)
{
	if (src == NULL)
		return (0);
	return (get_uint64(&src->lock_time, &src->record_time.start));
}

void	set_recordt_start(t_agent *dst)
{
	if (dst == NULL)
		return ;
	set_uint64(&dst->lock_time, &dst->record_time.start, get_time());
}

bool	schrodinger_time(t_agent *agent)
{
	uint64_t	out;

	if (agent == NULL)
		return (false);
	out = get_time() - get_recordt_start(agent);
	if (out < agent->record_time.max_wait)
		return (true);
	return (false);
}
