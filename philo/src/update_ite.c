#include "src.h"

u_int64_t	get_agent_ite(t_agent *src)
{
	if (src == NULL || src->record_ite.is_finite_ite == false)
		return (0);
	return (get_uint64(&src->lock_ite, &src->record_ite.ite));
}

void	set_agent_ite(t_agent *src)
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
	if (src->record_ite.is_finite_ite == false)
		return (true);
	// pthread_mutex_lock(src->lock_write);
	// write(1, ">>> ", 4);
	// ft_putnbr_fd(get_agent_ite(src), 1, "0123456789", 1);
	// write(1, "\n", 1);
	// pthread_mutex_unlock(src->lock_write);
	out = get_agent_ite(src);
	if (out < src->record_ite.max_ite)
		return (true);
	return (false);
}

bool	schrodinger_alive(t_agent *src)
{
	if (src == NULL)
		return (false);
	return (get_bool(&src->lock_alive, &src->alive));
}
