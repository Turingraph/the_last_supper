#include "happy_birthday/happy_birthday.h"

int	main(int len, char **str)
{
	if (len < 3)
		return (1);
	return (pthread_main(len - 1, (const char **)(str + 1),
		action_hbd_agent, action_hbd_monitor));
}
