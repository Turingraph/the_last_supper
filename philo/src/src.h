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
*	wait_in_lock = time_to_eat
*	wait_out_lock = time_to_sleep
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

typedef struct t_recordi
{
	bool			is_finite_ite;
	uint64_t		ite;
	uint64_t		max_ite;
	pthread_mutex_t	lock_ite;
}	t_recordi;

/*
max_wait = time_to_die
wait_in_lock = time_to_eat
wait_out_lock = time_to_sleep
*/

typedef struct t_recordt
{
	uint64_t		start;
	uint64_t		last;
	uint64_t		wait_in_lock;
	uint64_t		wait_out_lock;
	uint64_t		max_wait;
	pthread_mutex_t	lock_start;
	pthread_mutex_t	lock_last;
}	t_recordt;

typedef struct t_3rd_chakra
{
	pthread_mutex_t	*fork_left;
	pthread_mutex_t	*fork_right;
	bool			iseat;
	pthread_mutex_t	lock_iseat;
}	t_3rd_chakra;

typedef struct t_life
{
	bool			state;
	pthread_mutex_t	lock;
}	t_recordb;

typedef struct t_agent
{
	size_t			id;
	t_recordb			life;
	t_recordt		record_time;
	t_recordi		record_ite;
	t_3rd_chakra	chakra;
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

void			wait_until(uint64_t wakeup_time);
void			ft_usleep(uint64_t sleep_time);
uint64_t		get_time(void);

// update_chakra.c

bool			get_iseat(t_agent *src);
void			set_iseat(t_agent *src, bool state);
void			concentrate_chakra(t_3rd_chakra *src,
					bool yinyang, bool breathin);

// update_ite.c

uint64_t		get_recordi_ite(t_recordi *src);
void			set_recordi_ite(t_recordi *src);
bool			get_recordb(t_recordb *src);
void			set_recordb(t_recordb *src, bool state);
bool			schrodinger_ite(t_recordi *src);

// update_time.c

uint64_t		get_recordt_start(t_recordt *src);
uint64_t		get_recordt_last(t_recordt *src);
void			set_recordt_start(t_recordt *src);
void			set_recordt_last(t_recordt *src);
bool			schrodinger_time(t_recordt *src, t_3rd_chakra *chakra);

// update.c

void			set_bool(pthread_mutex_t *mutex, bool *dst, bool src);
bool			get_bool(pthread_mutex_t *mutex, bool *src);
void			set_uint64(pthread_mutex_t *mutex, uint64_t *dst,
					uint64_t src);
uint64_t		get_uint64(pthread_mutex_t *mutex, uint64_t *src);

// utils.c

size_t			ft_strlen(const char *str);
void			*malloc_talk(size_t elem_size, const char *comment);

// write.c

size_t			ft_putnbr_fd(int n, int fd, const char *base, size_t digits);
void			write_args_action(t_agent *src, t_say_action act);

#endif
