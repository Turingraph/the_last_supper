
42 Philosophers Tester  2026/12/22
Iterations: 10

Mandatory tests (eval sheet)            [0]

Normal tests                            [1]
Hardcore tests (a lot)                  [2]

Exit Tester                             [ESC]



Please choose:0
Mandatory tests

        1 800 200 200 10
1       Fail    [x]     status: starve
2       Fail    [x]     status: starve
3       Fail    [x]     status: starve
4       Fail    [x]     status: starve
5       Fail    [x]     status: starve
6       Fail    [x]     status: starve
7       Fail    [x]     status: starve
8       Fail    [x]     status: starve
9       Fail    [x]     status: starve
10      Fail    [x]     status: starve
        0 % correct
____________________________________________
        5 800 200 200 7
LOADING ^C
pc@pc-System-Product-Name:~/Desktop/school_assignment/king_gnu_complier/level_3/love_the_knowledge/42-philosophers-tester$ bash test.sh ../vacation/philo

42 Philosophers Tester  2026/12/22
Iterations: 10

Mandatory tests (eval sheet)            [0]

Normal tests                            [1]
Hardcore tests (a lot)                  [2]

Exit Tester                             [ESC]



Please choose:1

42 Philosophers Tester  2026/12/22
Iterations: 10

All tests                               [0]

Uneven numbers that shouldn't die       [1]
Even numbers that shouldn't die         [2]
All numbers that shouldn't die          [3]

Uneven numbers that should die          [4]
Even numbers that should die            [5]
All numbers that should die             [6]

Own tests                               [7]
Exit Tester                             [ESC]



Please choose:0
Testing uneven numbers - they shouldn't die

        5 800 200 200 10
1       Pass    [✓]     status: not starve
2       Pass    [✓]     status: not starve
3       Pass    [✓]     status: not starve
4       Pass    [✓]     status: not starve
5       Pass    [✓]     status: not starve
6       Pass    [✓]     status: not starve
7       Pass    [✓]     status: not starve
8       Pass    [✓]     status: not starve
9       Pass    [✓]     status: not starve
10      Pass    [✓]     status: not starve
        100 % correct
____________________________________________
        5 610 200 200 10
1       Pass    [✓]     status: not starve
2       Pass    [✓]     status: not starve
3       Pass    [✓]     status: not starve
4       Pass    [✓]     status: not starve
5       Pass    [✓]     status: not starve
6       Pass    [✓]     status: not starve
7       Pass    [✓]     status: not starve
8       Pass    [✓]     status: not starve
9       Pass    [✓]     status: not starve
10      Pass    [✓]     status: not starve
        100 % correct
____________________________________________
        199 610 200 200 10
1       Pass    [✓]     status: starve
2       Pass    [✓]     status: not starve
3       Pass    [✓]     status: starve
4       Pass    [✓]     status: starve
5       Pass    [✓]     status: starve
6       Pass    [✓]     status: starve
7       Pass    [✓]     status: starve
8       Pass    [✓]     status: starve
9       Pass    [✓]     status: starve
10      Pass    [✓]     643     69      is eating
        100 % correct
____________________________________________
Testing even numbers - they shouldn't die
        4 410 200 100 10
1       Pass    [✓]     status: not starve
2       Pass    [✓]     status: not starve
3       Pass    [✓]     status: not starve
4       Pass    [✓]     status: not starve
5       Pass    [✓]     status: not starve
6       Pass    [✓]     status: not starve
7       Pass    [✓]     status: not starve
8       Pass    [✓]     status: not starve
9       Pass    [✓]     status: not starve
10      Pass    [✓]     status: not starve
        100 % correct
____________________________________________
        4 410 200 200 10
1       Pass    [✓]     status: not starve
2       Pass    [✓]     status: not starve
3       Pass    [✓]     status: not starve
4       Pass    [✓]     status: not starve
5       Pass    [✓]     status: not starve
6       Pass    [✓]     status: not starve
7       Pass    [✓]     status: not starve
8       Pass    [✓]     status: not starve
9       Pass    [✓]     status: not starve
10      Pass    [✓]     status: not starve
        100 % correct
____________________________________________
        198 610 200 200 10
1       Pass    [✓]     status: starve
2       Pass    [✓]     status: starve
3       Pass    [✓]     status: starve
4       Pass    [✓]     699     186     is eating
5       Pass    [✓]     status: starve
6       Pass    [✓]     status: starve
7       Pass    [✓]     status: starve
8       Pass    [✓]     649     141     is sleeping
9       Pass    [✓]     status: starve
10      Pass    [✓]     status: starve
        100 % correct
____________________________________________
        198 800 200 200 10
1       Pass    [✓]     status: not starve
2       Pass    [✓]     status: not starve
3       Pass    [✓]     status: not starve
4       Pass    [✓]     status: not starve
5       Pass    [✓]     status: not starve
6       Pass    [✓]     5154    179     is eating
7       Pass    [✓]     status: not starve
8       Pass    [✓]     5212    18      is thinking
9       Pass    [✓]     status: not starve
10      Pass    [✓]     5370    98      is sleeping
        100 % correct
____________________________________________
Testing uneven numbers - one should die
        4 310 200 100 10
1       Fail    [x]     status: starve
2       Fail    [x]     status: starve
3       Fail    [x]     status: starve
4       Fail    [x]     status: not starve
5       Fail    [x]     status: starve
6       Fail    [x]     status: starve
7       Fail    [x]     status: not starve
8       Fail    [x]     status: starve
9       Fail    [x]     status: not starve
10      Fail    [x]     status: starve
        0 % correct
____________________________________________
        1 800 200 100 10
1       Fail    [x]     status: starve
2       Fail    [x]     status: starve
3       Fail    [x]     status: starve
4       Fail    [x]     status: starve
5       Fail    [x]     status: starve
6       Fail    [x]     status: starve
7       Fail    [x]     status: starve
8       Fail    [x]     status: starve
9       Fail    [x]     status: starve
10      Fail    [x]     status: starve
        0 % correct
____________________________________________
Testing even numbers - one should die
        3 599 200 200 10
1       Fail    [x]     status: starve
2       Fail    [x]     status: starve
3       Fail    [x]     status: starve
4       Fail    [x]     status: starve
5       Fail    [x]     status: starve
6       Fail    [x]     status: starve
7       Fail    [x]     status: starve
8       Fail    [x]     status: not starve
9       Fail    [x]     status: starve
10      Fail    [x]     status: starve
        0 % correct
____________________________________________
        31 599 200 200 10
1       Fail    [x]     status: starve
2       Fail    [x]     status: starve
3       Fail    [x]     status: starve
4       Fail    [x]     status: not starve
5       Fail    [x]     status: starve
6       Fail    [x]     status: starve
7       Fail    [x]     status: starve
8       Fail    [x]     status: starve
9       Fail    [x]     status: starve
10      Fail    [x]     status: starve
        0 % correct
____________________________________________
        131 596 200 200 10
1       Fail    [x]     status: starve
2       Fail    [x]     status: starve
3       Fail    [x]     status: starve
4       Fail    [x]     status: starve
5       Fail    [x]     status: starve
6       Fail    [x]     status: starve
7       Fail    [x]     status: starve
8       Fail    [x]     status: starve
9       Fail    [x]     status: starve
10      Fail    [x]     status: starve
        0 % correct
____________________________________________

RESULT: passed: 70      failed: 50
test.sh: line 350: [: 58.3333: integer expression expected
test.sh: line 352: [: 58.3333: integer expression expected
        58.3333 % correct
____________________________________________
