#include "happy_birthday/happy_birthday.h"

int	main(int len, char **str)
{
	if (len < 3)
		return (1);
	return (pthread_main(len - 1, (const char **)(str + 1),
		action_hbd_agent, action_hbd_monitor));
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/happy_birthday.out 5 20 10 10
valgrind --tool=helgrind ./out/happy_birthday.out 5 6 10 4
./out/happy_birthday.out 2 5 10

https://stackoverflow.com/questions/2612447/pinpointing-conditional-jump-or-move-depends-on-uninitialized-values-valgrin
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./out/happy_birthday.out 10 100 300

*/

/*
how to hide full path of cirrent dir
https://askubuntu.com/questions/16728/hide-current-working-directory-in-terminal
export PS1='\u@\h: '
*/
