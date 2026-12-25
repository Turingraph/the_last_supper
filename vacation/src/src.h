#ifndef SRC_H
# define SRC_H

# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <pthread.h>
# include <stdint.h>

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

typedef struct t_record_uint
{
	uint64_t		state;
	pthread_mutex_t	lock;
}	t_record_uint;

/*
max_wait = time_to_die
wait_in_lock = time_to_eat
wait_out_lock = time_to_sleep
*/

typedef struct t_recordt
{
	uint64_t		delay_first;
	uint64_t		start;
	uint64_t		last;
	uint64_t		wait_in_lock;
	uint64_t		wait_out_lock;
	uint64_t		max_wait;
	pthread_mutex_t	lock_start;
	pthread_mutex_t	lock_last;
}	t_recordt;

typedef struct t_recordb
{
	bool			state;
	pthread_mutex_t	lock;
}	t_recordb;

typedef struct t_agent
{
	size_t			id;
	t_recordb		*life;
	t_recordb		turn_on;
	t_recordt		record_time;
	t_recordi		record_ite;
	pthread_mutex_t	*lock_write;
	void			*options;
}	t_agent;

/*
length = number_of_philosophers
*/

typedef struct t_agent_arr
{
	size_t			length;
	t_agent			*arr;
	pthread_mutex_t	*lock_write;
}	t_agent_arr;

// atoi.c

int				f_atoi(const char *src, bool *is_int,
					const char *base, size_t digits);
t_intarr		destroy_intarr(t_intarr *dst);
t_intarr		create_intarr(size_t length, const char **str,
					bool is_positive_only);

// create_utils.c

t_recordb		*create_recordb(bool state);

// create.c

t_agent_arr		create_agent_arr(size_t length,
					uint64_t max_ite, uint64_t max_wait);
t_agent_arr		create_agents(size_t length, const char **str,
					void (*edit_option)(t_agent *dst, uint64_t option));

// destroy.c

t_agent_arr		destroy_agent_arr(t_agent_arr *dst);
t_agent_arr		destroy_agent_ops(t_agent_arr *dst,
					void (*destroy_options)(t_agent_arr *dst));

// pthread.c

bool			pthread_create_agents(t_agent_arr *agent_arr,
					pthread_t *ptharr, void *(action_agent)(void *src));
bool			pthread_create_monitor(t_agent_arr *agent_arr,
					pthread_t *ptharr, size_t other_thread,
					void *(action_monitor)(void *src));
bool			pthread_join_agents(t_agent_arr *agent_arr,
					pthread_t *ptharr, size_t other_threads);
int				pthread_main(int len, const char **str,
					void *(action_agent)(void *src),
					void *(action_monitor)(void *src));

// time.c

void			wait_until(uint64_t wakeup_time);
void			ft_usleep(uint64_t sleep_time);
uint64_t		get_time(void);

// update_arr.c

void			kill_agents_arr(t_agent_arr *dst);
void			turn_on_agent_arr(t_agent_arr *dst);

// update_ite.c

uint64_t		get_recordi_ite(t_recordi *src);
void			set_recordi_ite(t_recordi *src);
bool			schrodinger_ite(t_recordi *src);
bool			get_recordb(t_recordb *src);
void			set_recordb(t_recordb *src, bool state);

// update_time.c

uint64_t		get_recordt_start(t_recordt *src);
uint64_t		get_recordt_last(t_recordt *src);
void			set_recordt_start(t_recordt *src);
void			set_recordt_last(t_recordt *src);
bool			schrodinger_time(t_recordt *src);

// update.c

void			set_bool(pthread_mutex_t *mutex, bool *dst, bool src);
bool			get_bool(pthread_mutex_t *mutex, bool *src);
void			add_uint64(pthread_mutex_t *mutex, uint64_t *dst,
					uint64_t src);
void			set_uint64(pthread_mutex_t *mutex, uint64_t *dst,
					uint64_t src);
uint64_t		get_uint64(pthread_mutex_t *mutex, uint64_t *src);

// utils.c

size_t			ft_strlen(const char *str);

// write.c

size_t			ft_putnbr_fd(int n, int fd, const char *base, size_t digits);
void			write_agent(t_agent *src, void *option,
					void (*write_action)(t_agent *src, void *option));
void			write_default_die(t_agent *src, void *option);
void			write_debug_time(t_agent *src);


#endif
