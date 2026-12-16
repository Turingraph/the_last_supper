#include "src.h"

void	edit_option_max_wait(t_agent *dst, uint64_t option)
{
	if (dst == NULL)
		return ;
	(*dst).record_time.max_wait = option;
}

void	edit_option_max_ite(t_agent *dst, uint64_t option)
{
	if (dst == NULL)
		return ;
	(*dst).record_ite.max_ite = option;
}

void	edit_option_wait_in_lock(t_agent *dst, uint64_t option)
{
	if (dst == NULL)
		return ;
	(*dst).record_time.wait_in_lock = option;
}
