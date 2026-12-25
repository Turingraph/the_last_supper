
#include "src.h"
#include <sys/time.h>

void	wait_until(uint64_t wakeup_time)
{
	int			margin;
	uint64_t	time;

	margin = 5;
	while (1)
	{
		time = get_time();
		if (wakeup_time <= time + margin)
		{
			while (wakeup_time > time)
				time = get_time();
			break ;
		}
		else
		{
			usleep(1000 * (wakeup_time - time - margin));
		}
	}
}

void	ft_usleep(uint64_t sleep_time)
{
	uint64_t	start;

	if (sleep_time == 0)
		return ;
	start = get_time();
	while ((get_time() - start) < sleep_time)
		usleep(10);
}

uint64_t	get_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		return (0);
	return ((tv.tv_sec * (uint64_t)1000) + (tv.tv_usec / 1000));
}
