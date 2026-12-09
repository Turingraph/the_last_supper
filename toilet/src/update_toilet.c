#include "src.h"

void	set_last_time(t_toilet_user *dst)
{
	if (dst == NULL || dst->update_lock == NULL)
		return ;
	set_size_t(dst->update_lock, (size_t *)(&dst->last_time),
		(size_t)get_time());
}

void	set_num_pth_toilet(t_toilet_user *dst)
{
	if (dst == NULL || dst->update_lock == NULL || dst->num_pth < 2
		|| dst->num_pth_toilet == NULL)
		return ;
	set_size_t(dst->update_lock, (size_t *)&dst->num_pth_toilet,
		(size_t)(*dst->num_pth_toilet + 1) % dst->num_pth);
}

size_t	get_last_time(const t_toilet_user *dst)
{
	if (dst == NULL || dst->update_lock == NULL || dst->num_pth_toilet == NULL)
		return (0);
	return (get_size_t(dst->update_lock, dst->last_time));
}

size_t	get_num_pth_toilet(const t_toilet_user *dst)
{
	if (dst == NULL || dst->update_lock == NULL || dst->num_pth_toilet == NULL)
		return (0);
	return (get_size_t(dst->update_lock, (size_t)(*dst->num_pth_toilet)));
}

bool	get_is_continue(const t_toilet_user *dst)
{
	if (dst == NULL || dst->update_lock == NULL || dst->is_continue == NULL)
		return (false);
	return (get_bool(dst->update_lock, *dst->is_continue));
}

void	write_toilet_action(const t_toilet_user *dst, t_toilet_action mode, size_t time)
{
	if (dst == NULL)
		return ;
	pthread_mutex_lock(dst->printf_lock);
	ft_putnbr_fd(time, 1, "0123456789", 1);
	write(1, "\t", 1);
	ft_putnbr_fd(dst->id, 1, "0123456789", 1);
	write(1, " ", 1);
	if (mode == E_TOILET)
		write(1, "go to toilet.\n", 14);
	if (mode == E_GOOUT)
		write(1, "go out of toilet.\n", 18);
	if (mode == E_WAIT)
		write(1, "wait for the toilet.\n", 21);
	if (mode == E_EMBARRASS)
		write(1, "feel embrassed.\n", 16);
	pthread_mutex_unlock(dst->printf_lock);
}
