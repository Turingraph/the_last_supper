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
valgrind --tool=helgrind ./out/jotaro.out 1 60 10000 40

pc@pc-System-Product-Name: valgrind --tool=helgrind ./out/jotaro.out 1 60 1000000 40
==162841== Helgrind, a thread error detector
==162841== Copyright (C) 2007-2017, and GNU GPL'd, by OpenWorks LLP et al.
==162841== Using Valgrind-3.22.0 and LibVEX; rerun with -h for copyright info
==162841== Command: ./out/jotaro.out 1 60 1000000 40
==162841== 
0.      0th     304041  = 1     + 0
0.      1th     378538  = 361916        + 0
0.      2th     425169  = 378538        + 100
0.      3th     530976  = 526538        + 200
0.      4th     531402  = 530976        + 300
0.      5th     531804  = 531403        + 400
0.      6th     539725  = 531804        + 500
0.      7th     862720  = 542300        + 600
0.      8th     900906  = 865201        + 700
0.      9th     920922  = 900907        + 800
0.      10th    1293631 = 921516        + 900
0.      11th    1343172 = 1293631       + 1000
0.      12th    1360571 = 1343173       + 1100
0.      13th    1443274 = 1360571       + 1200
0.      14th    1577388 = 1459542       + 1300
0.      15th    1602656 = 1577389       + 1400
0.      16th    1679940 = 1602656       + 1500
0.      17th    1743170 = 1679940       + 1600
0.      18th    1783521 = 1743170       + 1700
0.      19th    1866173 = 1783521       + 1800
0.      20th    1986018 = 1871269       + 1900
0.      21th    2087342 = 1986385       + 2000
0.      22th    2216469 = 2087342       + 2100
0.      23th    2247053 = 2216470       + 2200
0.      24th    2317274 = 2259227       + 2300
0.      25th    2356301 = 2317274       + 2400
0.      26th    2645860 = 2356302       + 2500
0.      27th    2761630 = 2645860       + 2600
0.      28th    2811787 = 2761631       + 2700
0.      29th    2830309 = 2811787       + 2800
0.      30th    2882777 = 2830310       + 2900
0.      31th    2934870 = 2882777       + 3000
0.      32th    3270029 = 2938034       + 3100
0.      33th    3278650 = 3270029       + 3200
0.      34th    3282837 = 3278796       + 3300
0.      35th    3317846 = 3299430       + 3400
0.      36th    3373710 = 3321521       + 3500
0.      37th    3500409 = 3373711       + 3600
0.      38th    3578502 = 3500409       + 3700
0.      39th    4543815 = 3578502       + 3800
0 was 40 year old.      R.I.P. & Memento mori
==162841== 
==162841== Use --history-level=approx or =none to gain increased speed, at
==162841== the cost of reduced accuracy of conflicting-access information
==162841== For lists of detected and suppressed errors, rerun with: -s
==162841== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 357293439 from 50)
// Lol. Jotaro was not a slow lazy person but it take him one hour to count 0-40.

*/
