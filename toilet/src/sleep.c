#include"src.h"

long long	ft_get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return ((time.tv_sec * 1000) + (time.tv_usec / 1000));
}

void	ft_sleep(long long time)
{
	long long	start_time;

	start_time = ft_get_time();
	while (ft_get_time() - start_time < time)
		usleep(100);
}

/*
To Do List
1. Fix your current toilet simulation's data races.
2. Implement proper getter/setter functions.
3. Create a single-toilet resource protected by its own mutex.
4. Add a monitoring thread.
5. Implement safe simulation termination.
6. Test everything with ThreadSanitizer and Helgrind.
7. Start 42 Philosophers.
*/
