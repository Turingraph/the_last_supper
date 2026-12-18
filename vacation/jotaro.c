#include "jotaro/jotaro.h"

int	main(int len, char **str)
{
	if (len < 3)
		return (1);
	return (pthread_main(len - 1, (const char **)(str + 1),
		action_ora_agent, action_ora_monitor));
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/jotaro.out 1 6 30000 4
valgrind --tool=helgrind ./out/jotaro.out 1 60 1000000 40
valgrind --tool=helgrind ./out/jotaro.out 2 60 1000000 40
*/
