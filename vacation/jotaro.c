#include "jotaro/jotaro.h"

int	main(int len, char **str)
{
	if (len < 3)
		return (1);
	return (pthread_main(len - 1, (const char **)(str + 1),
		action_ora_agent, action_ora_monitor));
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/jotaro.out 5 20 10 10
valgrind --tool=helgrind ./out/jotaro.out 5 6 30000 4
*/
