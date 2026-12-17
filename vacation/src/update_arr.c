#include "src.h"

void	kill_agents_arr(t_agent_arr *dst)
{
	size_t	i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return ;
	i = 0;
	while (i < dst->length)
	{
		set_recordb(&dst->arr[i].life, false);
		i += 1;
	}
}

void	turn_on_agent_arr(t_agent_arr *dst)
{
	size_t	i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return ;
	i = 0;
	while (i < dst->length)
	{
		set_recordt_start(&dst->arr[i].record_time);
		i += 1;
	}
	i = 0;
	while (i < dst->length)
	{
		set_recordt_last(&dst->arr[i].record_time);
		i += 1;
	}
	i = 0;
	while (i < dst->length)
	{
		set_recordb(&dst->arr[i].turn_on, true);
		i += 1;
	}
}
