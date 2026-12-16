#include "src.h"

uint64_t	get_recordi_ite(t_recordi *src)
{
	if (src == NULL)
		return (0);
	return (get_uint64(&src->lock_ite, &src->ite));
}

void	set_recordi_ite(t_recordi *src)
{
	if (src == NULL)
		return ;
	set_uint64(&src->lock_ite, &src->ite, src->ite + 1);
}

bool	get_recordb(t_recordb *src)
{
	if (src == NULL)
		return (false);
	return (get_bool(&src->lock, &src->state));
}

void	set_recordb(t_recordb *src, bool state)
{
	if (src == NULL)
		return ;
	set_bool(&src->lock, &src->state, state);
}

bool	schrodinger_ite(t_recordi *src)
{
	if (src == NULL)
		return (false);
	if (src->is_finite_ite == false
		|| get_recordi_ite(src) < src->max_ite)
		return (true);
	return (false);
}

