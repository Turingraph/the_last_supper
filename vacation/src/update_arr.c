#include "src.h"

void	kill_agents_arr(t_agent_arr *dst)
{
	size_t	i;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return ;
	set_recordb(dst->record_write, false);
	i = 0;
	while (i < dst->length)
	{
		set_recordb(&dst->arr[i].record_life, false);
		i += 1;
	}
}

void	set_recordt_start(t_recordt *src, bool monitor)
{
	if (src == NULL)
		return ;
	if (monitor)
		set_uint64(&src->start_monitor.lock,
			&src->start_monitor.state, get_time());
	else
		set_uint64(&src->start.lock, &src->start.state, get_time());
}

void	turn_on_agent_arr(t_agent_arr *dst)
{
	size_t		i;
	uint64_t	current;

	if (dst == NULL || dst->arr == NULL || dst->length == 0)
		return ;
	i = 0;
	while (i < dst->length)
	{
		current = get_time();
		set_uint64(&dst->arr[i].record_time.start.lock,
			&dst->arr[i].record_time.start.state, current);
		set_uint64(&dst->arr[i].record_time.start_monitor.lock,
			&dst->arr[i].record_time.start_monitor.state, current);
		set_recordt_last(&dst->arr[i].record_time, true);
		set_recordb(&dst->arr[i].turn_on, true);
		i += 1;
	}
}

// void	turn_on_agent_arr(t_agent_arr *dst)
// {
// 	size_t		i;
// 	uint64_t	current;
// 	t_recordt	recordt;

// 	if (dst == NULL || dst->arr == NULL || dst->length == 0)
// 		return ;
// 	current = get_time();
// 	i = 0;
// 	while (i < dst->length)
// 	{
// 		recordt = dst->arr[i].record_time;
// 		set_uint64(&recordt.start.lock, &recordt.start.state, current);
// 		set_uint64(&recordt.start_monitor.lock,
// 			&recordt.start_monitor.state, current);
// 		set_recordt_last(&dst->arr[i].record_time, true);
// 		set_recordb(&dst->arr[i].turn_on, true);
// 		i += 1;
// 	}
// }
