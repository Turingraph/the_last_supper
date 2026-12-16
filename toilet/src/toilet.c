#include "src.h"

bool	get_need_skibidi(t_agent *dst)
{
	if (dst == NULL)
		return (false);
	return (get_bool(&dst->lock_need_skibidi, &dst->need_skibidi));
}

void	set_need_skibidi(t_agent *dst, bool state)
{
	if (dst == NULL)
		return ;
	set_bool(&dst->lock_need_skibidi, &dst->need_skibidi, state);
}
