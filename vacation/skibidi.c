#include "skibidi/skibidi.h"

int	main(int len, char **str)
{
	pthread_t			*ptharr;
	t_agent_arr			agent_arr;

	if (len < 2)
		return (1);
	agent_arr = create_agents_skibidi(len - 1, (const char **)(str + 1));
	if (agent_arr.length == 0 || agent_arr.arr == NULL)
		return (1);
	ptharr = malloc(sizeof(pthread_t) * (agent_arr.length + 2));
	if (ptharr == NULL)
		return ((int)destroy_agent_ops(&agent_arr, destroy_skibidis).length + 2);
	if (!pthread_create_agents(&agent_arr, ptharr, action_skibidi_agent))
		return (3);
	if (!pthread_create_monitor(&agent_arr, ptharr,
				0, action_skibidi_monitor))
		return (4);
	if (!pthread_create_monitor(&agent_arr, ptharr,
				1, action_skibidi_reset))
		return (5);
	if (!pthread_join_agents(&agent_arr, ptharr, 2))
		return (6);
	free(ptharr);
	return ((int)destroy_agent_ops(&agent_arr, destroy_skibidis).length);
}

/*
valgrind --leak-check=full --show-leak-kinds=all ./out/skibidi.out 1 29 1005 200 400
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./out/skibidi.out 1 29 1005 200 400
valgrind --tool=helgrind ./out/skibidi.out 1 29 1005 200 400
*/

/*
==484065== Memcheck, a memory error detector
==484065== Copyright (C) 2002-2022, and GNU GPL'd, by Julian Seward et al.
==484065== Using Valgrind-3.22.0 and LibVEX; rerun with -h for copyright info
==484065== Command: ./out/skibidi.out 1 29 1005 200 400
==484065== 
==484065== Thread 4:
==484065== Conditional jump or move depends on uninitialised value(s)
==484065==    at 0x10978A: action_skibidi_reset (in /home/pc/Desktop/school_assignment/king_gnu_complier/level_3/love_the_knowledge/vacation/out/skibidi.out)
==484065==    by 0x490A873: start_thread (pthread_create.c:447)
==484065==    by 0x4997903: clone (clone.S:100)
==484065== 
0 was 0 year old.       R.I.P. & Memento mori
==484065== Thread 1:
==484065== Conditional jump or move depends on uninitialised value(s)
==484065==    at 0x490D49A: pthread_mutex_destroy@@GLIBC_2.2.5 (pthread_mutex_destroy.c:31)
==484065==    by 0x1099FC: destroy_skibidis (in /home/pc/Desktop/school_assignment/king_gnu_complier/level_3/love_the_knowledge/vacation/out/skibidi.out)
==484065==    by 0x10A786: destroy_agent_ops (in /home/pc/Desktop/school_assignment/king_gnu_complier/level_3/love_the_knowledge/vacation/out/skibidi.out)
==484065==    by 0x109453: main (in /home/pc/Desktop/school_assignment/king_gnu_complier/level_3/love_the_knowledge/vacation/out/skibidi.out)
==484065== 
==484065== Conditional jump or move depends on uninitialised value(s)
==484065==    at 0x490D4A6: pthread_mutex_destroy@@GLIBC_2.2.5 (pthread_mutex_destroy.c:33)
==484065==    by 0x1099FC: destroy_skibidis (in /home/pc/Desktop/school_assignment/king_gnu_complier/level_3/love_the_knowledge/vacation/out/skibidi.out)
==484065==    by 0x10A786: destroy_agent_ops (in /home/pc/Desktop/school_assignment/king_gnu_complier/level_3/love_the_knowledge/vacation/out/skibidi.out)
==484065==    by 0x109453: main (in /home/pc/Desktop/school_assignment/king_gnu_complier/level_3/love_the_knowledge/vacation/out/skibidi.out)
==484065== 
==484065== 
==484065== HEAP SUMMARY:
==484065==     in use at exit: 0 bytes in 0 blocks
==484065==   total heap usage: 9 allocs, 9 frees, 1,300 bytes allocated
==484065== 
==484065== All heap blocks were freed -- no leaks are possible
==484065== 
==484065== Use --track-origins=yes to see where uninitialised values come from
==484065== For lists of detected and suppressed errors, rerun with: -s
==484065== ERROR SUMMARY: 3 errors from 3 contexts (suppressed: 0 from 0)
*/

/*
==491587== Memcheck, a memory error detector
==491587== Copyright (C) 2002-2022, and GNU GPL'd, by Julian Seward et al.
==491587== Using Valgrind-3.22.0 and LibVEX; rerun with -h for copyright info
==491587== Command: ./out/skibidi.out 1 29 1005 200 400
==491587== 
==491587== Thread 4:
==491587== Conditional jump or move depends on uninitialised value(s)
==491587==    at 0x10978A: action_skibidi_reset (in /home/pc/Desktop/school_assignment/king_gnu_complier/level_3/love_the_knowledge/vacation/out/skibidi.out)
==491587==    by 0x490A873: start_thread (pthread_create.c:447)
==491587==    by 0x4997903: clone (clone.S:100)
==491587== 
0 was 0 year old.       R.I.P. & Memento mori
==491587== 
==491587== HEAP SUMMARY:
==491587==     in use at exit: 0 bytes in 0 blocks
==491587==   total heap usage: 9 allocs, 9 frees, 1,300 bytes allocated
==491587== 
==491587== All heap blocks were freed -- no leaks are possible
==491587== 
==491587== Use --track-origins=yes to see where uninitialised values come from
==491587== For lists of detected and suppressed errors, rerun with: -s
==491587== ERROR SUMMARY: 1 errors from 1 contexts (suppressed: 0 from 0)
*/
