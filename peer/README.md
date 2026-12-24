*This project has been created as part of the 42 curriculum by ptorsaku.*

# Philosophers

## Description

Philosophers is a C simulation of the dining philosophers problem. Philosophers sit around a table with one fork between each pair of neighbors. Each philosopher needs both adjacent forks to eat. After eating, they put the forks down, sleep, then think before trying again.

The goal is to learn how concurrent threads share resources, avoid deadlock, and keep track of time. This repository implements the mandatory part of the project using POSIX threads and mutexes.

## Instructions

### Requirements and Build

You need `make` and a C compiler that supports POSIX threads. From the repository root, enter the `philo` directory and build the program.

```sh
cd philo
make
```

The [Makefile](philo/Makefile) builds the `philo` executable with `cc -Wall -Wextra -Werror -pthread`. Run the remaining commands from this directory.

- `make clean` removes the object files.
- `make fclean` also removes the executable.
- `make re` performs a full rebuild.

### Run and Quick Start

Start with five philosophers and a goal of seven meals each.

```sh
./philo 5 800 200 200 7
```

Each philosopher has 800 ms to start a meal, spends 200 ms eating, then sleeps for 200 ms. The simulation ends when everyone has completed at least seven meals or when a philosopher dies, whichever happens first.

### Arguments

```text
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

| Argument | Meaning |
| --- | --- |
| `number_of_philosophers` | Number of philosophers and forks at the table. |
| `time_to_die` | Time limit (ms) to start eating. The clock starts with the simulation and resets at the start of each meal. |
| `time_to_eat` | Time (ms) spent eating with both forks. |
| `time_to_sleep` | Time (ms) spent sleeping after a meal. |
| `number_of_times_each_philosopher_must_eat` | Optional minimum number of completed meals per philosopher. |

Without the last argument, the simulation runs until someone dies. Press Ctrl+C to interrupt a running simulation.

### Reading the Output

Try the same timings with one philosopher.

```sh
./philo 1 800 200 200
```

There is only one fork, so the philosopher cannot start a meal. A typical run prints these two lines.

```text
0 1 has taken a fork
800 1 died
```

The first number is the elapsed time in milliseconds. The second is the philosopher's ID, starting at 1. Timestamps and the order of events can vary between runs.

### Error Handling

The [argument parser](philo/main.c) accepts positive decimal integers up to `INT_MAX`, with an optional leading `+`. Invalid input prints `philo: invalid arguments` to standard error. The program returns `1` for invalid input or startup failure and `0` when a philosopher dies or everyone reaches the meal goal.

### Quick Checks

After `make`, run these commands one at a time in `philo/`. The final `2` sets a goal of two meals per philosopher.

```sh
norminette *.c *.h
readelf -Ws *.o | grep OBJECT
valgrind --leak-check=full ./philo 5 800 200 200 2
valgrind --tool=helgrind ./philo 5 800 200 200 2
```

- **Global variables (Linux)** — No output means the object files contain no `OBJECT` symbols. Check the source for variables declared outside functions as well.
- **[Memory leaks](https://valgrind.org/docs/manual/mc-manual.html)** — Look for `0 bytes in 0 blocks` at exit.
- **Helgrind** — Look for `ERROR SUMMARY: 0 errors`. For a second check, replace `helgrind` with [`drd`](https://valgrind.org/docs/manual/drd-manual.html).

For another data race check, build and run ThreadSanitizer (TSan).

```sh
cc -g -pthread -fsanitize=thread *.c -o philo_tsan
./philo_tsan 5 800 200 200 2
```

To check memory access and undefined behavior, use a [separate build](https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html) with ASan and UBSan.

```sh
cc -g -pthread -fsanitize=address,undefined *.c -o philo_asan
./philo_asan 5 800 200 200 2
```

Check for sanitizer warnings. Use the regular `./philo` for timing tests. Remove the test binaries with `rm -f philo_tsan philo_asan`.

## Design and Implementation

### How Philosophers Start Their First Meal

[Table setup](philo/table.c) creates one worker thread per philosopher and one mutex per fork. All workers share the same start time. With two or more philosophers, [ft_worker()](philo/routine.c) calls [ft_start_delay()](philo/time.c) **once** to decide when to first reach for a fork. Workers with a delay print `is thinking` and wait until their target time.

**Even number of philosophers.** Odd IDs can try immediately. Even IDs wait one eating interval. With `./philo 4 800 200 200 2`, philosophers 1 and 3 sit opposite each other and can eat together. An ideal run looks like this.

| Elapsed time | Odd IDs (1 and 3) | Even IDs (2 and 4) |
| --- | --- | --- |
| 0–200 ms | Eat their first meal | Think and wait |
| 200–400 ms | Sleep | Eat their first meal |
| 400–600 ms | Eat their second meal | Sleep |
| 600–800 ms | Sleep | Eat their second meal |

**Odd number of philosophers.** With five seats, philosophers 1 and 5 both have odd IDs and share fork 0. Starting all odd IDs together would make them compete for that fork immediately. Instead, each worker gets a different time for its first attempt.

For `./philo 5 800 200 200 7`, philosophers 1 and 4 have the first two slots. They can eat at the same time because they use different forks.

| Target time | Philosopher | Forks needed |
| ---: | ---: | --- |
| 0 ms | 1 | 0 and 1 |
| 100 ms | 4 | 3 and 4 |
| 200 ms | 2 | 1 and 2 |
| 300 ms | 5 | 0 and 4 |
| 400 ms | 3 | 2 and 3 |

Each target marks the earliest time a worker can **try** to pick up a fork. A worker can start eating only after it acquires both forks. After the first meal, each worker sleeps, thinks and tries again independently.

### Sharing the Forks

Workers always lock the lower fork index first. At a table of five, philosopher 1 needs forks 0 and 1, while philosopher 5 needs forks 4 and 0. Both reach for fork 0 first. Whoever gets it can take the second fork while the other waits. Because every worker can only wait for a higher index while holding a fork, the chain of waiting workers cannot form a circle.

### Following a Meal

Consider philosopher 4 in the five-person example. Suppose both forks are available at 100 ms.

1. The [worker](philo/routine.c) locks both forks and logs each pickup.
2. At 100 ms, the worker records the meal start and prints `100 4 is eating`. The next deadline is now 900 ms.
3. The worker holds both forks for 200 ms. At 300 ms or later, it checks for an expired deadline before counting the meal, then releases both forks.
4. If the simulation is still running, the worker sleeps for 200 ms and then thinks. With these five-person settings, it waits another 100 ms before trying again.

The deadline runs throughout eating, sleeping, and thinking. Waiting for a fork also uses up the time left before the next meal.

### Monitoring and Shutdown

The [main thread](philo/monitor.c) monitors the earliest deadline. Workers also check it while [waiting](philo/time.c), before logging an action, and when starting or finishing a meal. The [shared state](philo/state.c) and [log output](philo/log.c) use the same mutex, `table_lock`. The first thread to detect an expired deadline sets the stop flag and prints `died` while holding that lock.

With a goal of seven meals, the program counts a philosopher as finished only when they complete their seventh meal. They can keep eating while others catch up. Once the simulation stops, the main thread joins the workers, destroys the mutexes, and frees the fork and philosopher arrays.

## Resources

### Concurrency and Debugging

- [The Dining Philosophers Problem](https://diningphilosophers.eu/) — Interactive simulations and animations comparing how different strategies handle deadlock and fairness.
- [Cornell CS 4410, Deadlock](https://www.cs.cornell.edu/courses/cs4410/2018su/lectures/lec10-deadlock.html) — The dining philosophers problem, circular wait, and lock ordering.
- [Valgrind Helgrind Manual](https://valgrind.org/docs/manual/hg-manual.html) — Detecting data races, inconsistent lock ordering, and pthread API errors.

### Linux Manual Pages

- **Threads** — [pthread_create(3)](https://man7.org/linux/man-pages/man3/pthread_create.3.html) and [pthread_join(3)](https://man7.org/linux/man-pages/man3/pthread_join.3.html).
- **Mutexes** — [pthread_mutex_lock(3p) and pthread_mutex_unlock(3p)](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html).
- **Timing** — [gettimeofday(2)](https://man7.org/linux/man-pages/man2/gettimeofday.2.html) and [usleep(3)](https://man7.org/linux/man-pages/man3/usleep.3.html).

### Studied Repositories

- [mcombeau/philosophers](https://github.com/mcombeau/philosophers) — Uses a separate thread to monitor the philosophers.
- [dpetrosy/42-Philosophers](https://github.com/dpetrosy/42-Philosophers) — Uses separate locks for meal data and output.
- [To0nsa/philo](https://github.com/To0nsa/philo) — Chooses which fork to pick up first based on whether the philosopher's ID is odd or even.

### AI Usage

I used Codex to study thread synchronization, compare fork ordering strategies, and explore how scheduling affects meal deadlines.

Codex provided a separate reference implementation and suggested potential code improvements during code review, including deadline checks, logging, and handling partial startup failures.

Codex also proposed the startup delay formula, provided sample code for `ft_start_delay()`, and helped test it with different numbers of philosophers.

I also used Codex to draft and revise this README.

I am responsible for the implementation decisions and the final submission.

## Additional

### Functions Used

The examples below show calls from this project. In [philo.h](philo/philo.h), `t_table` holds the shared simulation state and `t_philo` describes one seat. Each seat points to the table and to its two neighboring fork mutexes.

The six `pthread_` functions below come from `<pthread.h>`. They return `0` on success or an error number on failure.

#### pthread_create()

```c
if (pthread_create(&table->philo_array[i].thread, NULL,
        ft_worker, &table->philo_array[i]) != 0)
    return (STATUS_THREAD_FAILED);
table->threads_ready++;
```

[ft_start_workers()](philo/table.c) starts one thread per seat. The first argument tells the function where to store the thread ID, and `NULL` selects the default attributes. The new thread runs `ft_worker()` with the address of its own seat. That address stays valid as the loop advances to the next index.

#### pthread_join()

```c
pthread_join(table->philo_array[i++].thread, NULL);
```

[ft_close_table()](philo/table.c) waits for each worker to finish. The second argument is `NULL` because the main thread does not need the worker's return value. The seat and fork arrays must stay alive until every worker has finished using them.

#### pthread_mutex_init()

```c
if (pthread_mutex_init(&table->fork_array[i], NULL) != 0)
    return (STATUS_MUTEX_FAILED);
table->forks_ready++;
```

Allocating the fork array reserves memory. [Initializing each mutex](https://man7.org/linux/man-pages/man3/pthread_mutex_destroy.3p.html) makes it ready to use, initially unlocked. The table also has a separate mutex, `table_lock`, for shared state and output.

#### pthread_mutex_lock()

```c
pthread_mutex_lock(philo->first_fork);
```

In [ft_eat()](philo/routine.c), the worker waits if another philosopher holds this fork. Once it owns the first fork, it logs the pickup and tries to lock the second one. It needs both before it can start eating.

#### pthread_mutex_unlock()

```c
pthread_mutex_unlock(philo->second_fork);
pthread_mutex_unlock(philo->first_fork);
```

The worker releases both forks before sleeping. If the simulation stops during a meal, `ft_eat()` still reaches these two calls so other workers waiting for a fork can finish.

#### pthread_mutex_destroy()

```c
pthread_mutex_destroy(&table->fork_array[i++]);
```

After joining the workers, `ft_close_table()` destroys each initialized fork mutex and then `table_lock`. Destroying a mutex ends its use. The separate `free()` calls release the memory allocated for the arrays.

#### gettimeofday()

```c
struct timeval time;

if (gettimeofday(&time, NULL) != 0)
    return (0);
return ((long long)time.tv_sec * 1000000 + time.tv_usec);
```

[ft_now_us()](philo/time.c) uses `gettimeofday()` from `<sys/time.h>` to read the clock. It combines seconds and microseconds into one timestamp and returns `0` if the call fails. For the log, the program subtracts the shared start time and divides the difference by 1,000 to get elapsed milliseconds.

#### usleep()

```c
usleep((useconds_t)delay);
```

`usleep()` from `<unistd.h>` pauses the calling thread for a duration in microseconds. [ft_wait_until()](philo/time.c) requests at most 3,000 µs per pause, or less if the action ends or a philosopher's deadline arrives sooner. A thread can wake up late, so it reads the clock again after each pause.

### Understanding the Implementation

#### Why pick up the lower-numbered fork first?

[ft_seat()](philo/table.c) numbers philosophers from 1 and indexes forks from 0. For seat index `i`, the neighboring forks are `i` and `(i + 1) % philo_count`. The modulo wraps the last seat back to fork 0.

| Philosopher | Neighboring forks | First lock | Second lock |
| --- | --- | --- | --- |
| 1 | 0 and 1 | 0 | 1 |
| 2 | 1 and 2 | 1 | 2 |
| 3 | 2 and 3 | 2 | 3 |
| 4 | 3 and 4 | 3 | 4 |
| 5 | 4 and 0 | 0 | 4 |

If everyone picked up fork `i` first, all five could hold one fork and wait forever for the next. Swapping the last pair breaks that cycle. If philosopher 1 holds fork 0, philosopher 5 waits for it **without holding fork 4**, leaving fork 4 available to philosopher 4.

This order prevents circular wait. It cannot guarantee how soon a particular worker will get both forks. With one philosopher, both pointers refer to fork 0, so `ft_alone()` locks it only once.

#### How does an odd table assign the first fork attempts?

For an odd table with at least three seats, [ft_start_delay()](philo/time.c) calculates the delay in microseconds.

```c
s_t_e_philos = table->philo_count / 2;
order = ((philo->id - 1) * s_t_e_philos) % (table->philo_count);
step = (table->eat_us + s_t_e_philos - 1) / s_t_e_philos;
delay = order * step;
```

For five philosophers and a 200 ms meal, consider philosopher 4.

| Variable | Meaning | Calculation |
| --- | --- | --- |
| `s_t_e_philos` | Maximum number who can eat at once | `5 / 2 = 2` with integer division |
| `order` | Slot for the first attempt, starting at zero | `((4 - 1) × 2) % 5 = 1` |
| `step` | Time between slots, rounded up to a whole microsecond | `200,000 / 2 = 100,000 µs` |
| `delay` | Time from the shared start to the first attempt | `1 × 100,000 µs = 100 ms` |

Moving two slots per seat puts neighbors at least two slots apart, including philosophers 5 and 1. That gives them at least one eating interval between their planned attempts. If philosopher 4 first runs at 3 ms, it waits until 100 ms on the shared clock.

#### Why add thinking time when the table has an odd number of philosophers?

The extra wait depends on **how many people are at the table**. At a table of five, all five workers use the same rule after sleeping, including philosophers 2 and 4. The goal is to give neighbors a chance to eat before a worker tries to pick up the forks again.

**Why does the fifth seat make a difference?**

Suppose eating takes 200 ms and sleeping takes 200 ms. If everyone tries to eat again immediately after sleeping, each philosopher wants a new meal every 400 ms.

| Table | Forks in use while 1 and 3 eat | Forks left | Maximum eating at once |
| --- | --- | --- | ---: |
| 4 people | 0, 1, 2, 3 | None | 2 |
| 5 people | 0, 1, 2, 3 | 4 | 2 |

With four people, philosophers 1 and 3 can eat for 200 ms, then 2 and 4 can eat for 200 ms. By the time 1 and 3 wake up, everyone has had a turn.

With five people, whenever 1 and 3 eat together, fork 4 is free, but philosopher 5 also needs fork 0, which philosopher 1 is holding. The fifth seat adds one more meal to serve without increasing the number of people who can eat at once.

**Where do the extra 100 ms come from?**

1. Five meals require `5 × 200 = 1,000` ms of eating time in total.
2. At most two people can eat together. If both places stay busy, an evenly shared schedule needs an average of `1,000 / 2 = 500` ms between the starts of one person's meals.
3. Eating and sleeping already take `200 + 200 = 400` ms. That leaves **`500 − 400 = 100` ms** to spend thinking before asking for forks again.

For example, if a philosopher starts eating at 0 ms, finishes at 200 ms and wakes up at 400 ms, the worker prints `is thinking` at 400 ms and aims to try again at 500 ms. The actual meal may start later if a fork is busy.

**How does this become the formula in [ft_rest()](philo/routine.c)?**

Let `N` be the number of philosophers, `E` the eating time, and `S` the sleeping time. On an odd table of at least three, integer division gives `k = N / 2` simultaneous eaters and one person left over. That means `N = 2k + 1`.

```text
Target interval = N × E / k
                = (2k + 1) × E / k
                = 2E + E / k

Extra wait      = target interval − eating − sleeping
                = 2E + E / k − E − S
                = E + E / k − S
```

The code uses microseconds and only waits when the result is positive.

```c
delay = table->eat_us + (table->eat_us / (table->philo_count / 2))
    - table->sleep_us;
if ((table->philo_count) % 2 && (delay > 0))
    return (ft_wait_until(table, start + delay));
```

| Philosophers | Eat | Sleep | Extra wait after sleep |
| ---: | ---: | ---: | --- |
| 4 | 200 ms | 200 ms | 0 ms because the table is even |
| 5 | 200 ms | 200 ms | 200 + 100 − 200 = **100 ms** |
| 5 | 200 ms | 300 ms | 200 + 100 − 300 = **0 ms** |
| 5 | 200 ms | 400 ms | The result is negative, so the wait is **0 ms** |

This delay is a scheduling choice. Workers still print `is thinking` when the extra wait is zero. The delay can reduce competition for forks, but it cannot guarantee a turn before the deadline.

**Why can `is thinking` appear before the first meal?** At startup, [ft_worker()](philo/routine.c) prints it for any worker with a nonzero initial delay. In the five-person example, philosopher 4 waits until 100 ms and philosopher 3 waits until 400 ms. After each sleep, [ft_rest()](philo/routine.c) prints the same message and calculates a fresh wait using the eating and sleeping times.

#### Why check deadlines at both the start and end of a meal?

Suppose a philosopher starts eating at 100 ms with `time_to_die = 800`. The deadline is 900 ms, even if the meal ends at 300 ms.

- **Before starting a meal**, [ft_begin_meal()](philo/state.c) checks the earliest deadline at the table before updating `lastmeal`. A worker arriving at exactly 900 ms cannot erase its own expired deadline by starting a new meal.
- **Before counting a meal**, `ft_finish_meal()` checks again. If another philosopher has already expired, the last required meal cannot end the simulation before that death is reported.

The [monitor](philo/monitor.c) and the workers use the same `table_lock` for these checks. The thread that first detects a death sets `stop` and prints `died` before releasing the lock. Later checks see `stop` and return without printing another line.

#### How does the monitor find the next deadline?

`nearest_deathline` points to the philosopher whose deadline comes first. Suppose philosophers 1 and 2 are due at 900 ms and 950 ms. If philosopher 2 starts a new meal, philosopher 1 is still due first. But if philosopher 1 starts a new meal, [ft_check_next_dead()](philo/state.c) scans the table again to find the new earliest deadline. This saves a full scan on every clock check.

#### Why track forks and threads separately?

Suppose the third fork initializes successfully but creating the third worker fails. At that point, `forks_ready` is 3 and `threads_ready` is 2. [ft_close_table()](philo/table.c) sets `stop` and unlocks `table_lock` so the two workers waiting for the start time can see the flag and exit. It then joins two threads and destroys three fork mutexes before releasing the remaining resources.
