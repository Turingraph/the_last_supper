#include "skibidi.h"

bool	get_skibidi_urge(t_skibidi *src)
{
	if (src == NULL)
		return (false);
	return (get_bool(&src->lock_urge, &src->urge));
}

void	set_skibidi_urge(t_skibidi *src, bool state)
{
	if (src == NULL)
		return ;
	set_bool(&src->lock_urge, &src->urge, state);
}

void	where_is_skibidi(t_agent *src, void *option)
{
	if (option != NULL || src == NULL)
		return ;
	ft_putnbr_fd(src->id, 1, "0123456789", 1);
	write(1, ".\t", 2);
	ft_putnbr_fd(get_recordi_ite(&src->record_ite), 1, "0123456789", 1);
	write(1, "th\t", 3);
	ft_putnbr_fd(get_time() - get_recordt_start(&src->record_time, false), 1, "0123456789", 1);
	write(1, "\t- ", 3);
	ft_putnbr_fd(get_recordt_last(&src->record_time), 1, "0123456789", 1);
	write(1, "\t= ", 3);
	ft_putnbr_fd(
		get_time() - get_recordt_last(&src->record_time) - get_recordt_start(&src->record_time, false),
		1, "0123456789", 1);
	write(1, "\t< ", 3);
	ft_putnbr_fd(src->record_time.max_wait, 1, "0123456789", 1);
	write(1, "\n", 1);
}
