#include "src.h"

bool	get_iseat(t_agent *src)
{
	if (src == NULL)
		return (false);
	return (get_bool(&src->lock_iseat, &src->iseat));
}

void	set_iseat(t_agent *src, bool state)
{
	if (src == NULL)
		return ;
	set_bool(&src->lock_iseat, &src->iseat, state);
}
