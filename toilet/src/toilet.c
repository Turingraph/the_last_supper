#include "src.h"

bool	get_need_toilet(t_agent *dst)
{
	if (dst == NULL)
		return (false);
	return (get_bool(&dst->lock_need_toilet, &dst->need_toilet));
}

void	set_need_toilet(t_agent *dst, bool state)
{
	if (dst == NULL)
		return ;
	set_bool(&dst->lock_need_toilet, &dst->need_toilet, state);
}
