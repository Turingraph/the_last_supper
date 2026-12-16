#include "src.h"

uint64_t	get_recordi_ite(t_agent *src)
{
	if (src == NULL)
		return (0);
	return (get_uint64(&src->lock_ite, &src->record_ite.ite));
}

void	set_recordi_ite(t_agent *src)
{
	if (src == NULL)
		return ;
	set_uint64(&src->lock_ite, &src->record_ite.ite, src->record_ite.ite + 1);
}

void	set_agent_alive(t_agent *src, bool state)
{
	if (src == NULL)
		return ;
	set_bool(&src->lock_alive, &src->alive, state);
}

bool	schrodinger_ite(t_agent *src)
{
	u_int16_t	out;

	if (src == NULL)
		return (false);
	out = get_recordi_ite(src);
	if (out < src->record_ite.max_ite)
		return (true);
	return (false);
}

bool	get_recordb(t_agent *src)
{
	if (src == NULL)
		return (false);
	return (get_bool(&src->lock_alive, &src->alive));
}
