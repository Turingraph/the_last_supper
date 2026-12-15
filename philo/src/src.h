#ifndef SRC_H
# define SRC_H

# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <stdint.h>
# include <pthread.h>

typedef enum t_say_action
{
	SAY_DIE,
	SAY_EAT,
	SAY_FORK_LEFT,
	SAY_FORK_RIGHT,
	SAY_SLEEP,
	SAY_THINK,
}	t_say_action;

/*
Input
*	length = number_of_philosophers
*	max_wait = time_to_die
*	wait_active = time_to_eat
*	wait_inactive = time_to_sleep
*	max_ite = [number_of_times_each_philosopher_must_eat]
*/

typedef struct t_intarr
{
	size_t	length;
	int		*arr;
}	t_intarr;

/*
ite = current_number_of_times_each_philosopher_eat
max_ite = number_of_times_each_philosopher_must_eat
*/

typedef struct t_record_ite
{
	bool		is_finite_ite;
	u_int64_t	ite;
	u_int64_t	max_ite;
}	t_record_ite;

/*
max_wait = time_to_die
wait_active = time_to_eat
wait_inactive = time_to_sleep
*/

typedef struct t_record_time
{
	u_int64_t	start;
	u_int64_t	last;
	u_int64_t	wait_active;
	u_int64_t	wait_inactive;
	u_int64_t	max_wait;
}	t_record_time;

typedef struct t_fork_pair
{
	pthread_mutex_t	*left;
	pthread_mutex_t	*right;
}	t_fork_pair;

typedef struct t_agent
{
	size_t			id;
	bool			alive;
	bool			iseat;
	t_say_action	say_action;
	t_record_time	record_time;
	t_record_ite	record_ite;
	pthread_mutex_t	lock_iseat;
	pthread_mutex_t	lock_time;
	pthread_mutex_t	lock_alive;
	pthread_mutex_t	lock_ite;
	t_fork_pair		fork_pair;
	pthread_mutex_t	*lock_write;
}	t_agent;

/*
length = number_of_philosophers
*/

typedef struct t_agent_arr
{
	size_t		length;
	t_agent		*arr;
}	t_agent_arr;

// action.c

void			*action_monitor(void *input);
void			*action_agent(void *input);

// atoi.c

int				f_atoi(const char *src, bool *is_int,
					const char *base, size_t digits);
t_intarr		destroy_intarr(t_intarr *dst);
t_intarr		create_intarr(size_t length, const char **str);

// create.c

t_agent_arr		destroy_agent_arr(t_agent_arr *dst);
t_agent_arr		create_agents(size_t length, const char **str);

// time.c

void			wait_until(u_int64_t wakeup_time);
void			ft_usleep(uint64_t sleep_time);
u_int64_t		get_time(void);

// update_iseat.c

bool			get_iseat(t_agent *src);
void			set_iseat(t_agent *src, bool state);

// update_ite.c

u_int64_t		get_agent_ite(t_agent *src);
void			set_agent_ite(t_agent *src);
void			set_agent_alive(t_agent *src, bool state);
bool			schrodinger_ite(t_agent *src);
bool			schrodinger_alive(t_agent *src);

// update_time.c

u_int64_t		get_time_start(t_agent *src);
void			set_time_start(t_agent *dst);
void			set_time_last(t_agent *dst);
bool			schrodinger_time(t_agent *agent);

// update.c

void			set_bool(pthread_mutex_t *mutex, bool *dst, bool src);
bool			get_bool(pthread_mutex_t *mutex, bool *src);
void			set_uint64(pthread_mutex_t *mutex, u_int64_t *dst,
					u_int64_t src);
u_int64_t		get_uint64(pthread_mutex_t *mutex, u_int64_t *src);

// utils.c

size_t			ft_strlen(const char *str);
void			*malloc_talk(size_t elem_size, const char *comment);

// write.c

size_t			ft_putnbr_fd(int n, int fd, const char *base, size_t digits);
void			write_args_action(t_agent *src, t_say_action act);

#endif
