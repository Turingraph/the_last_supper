#ifndef SRC_H
# define SRC_H

# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <stdint.h>
# include <pthread.h>

typedef struct t_intarr
{
	size_t	length;
	int		*arr;
}	t_intarr;

typedef struct t_recordi
{
	size_t	ite;
	size_t	max_ite;
}	t_recordi;

typedef struct t_recordt
{
	uint64_t	start;
	uint64_t	wait;
	uint64_t	max_wait;
}	t_recordt;

typedef struct t_agent
{
	size_t			id;
	bool			alive;
	bool			need_skibidi;
	t_recordt	record_time;
	t_recordi	record_ite;
	pthread_mutex_t	lock_time;
	pthread_mutex_t	lock_alive;
	pthread_mutex_t	lock_ite;
	pthread_mutex_t	lock_need_skibidi;
	pthread_mutex_t	*lock_skibidi;
	pthread_mutex_t	*lock_write;
}	t_agent;

typedef struct t_agent_arr
{
	size_t		length;
	t_agent		*arr;
}	t_agent_arr;

// action.c

void			*action_monitor(void *input);
void			*action_reset(void *input);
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

// skibidi.c

bool			get_need_skibidi(t_agent *dst);
void			set_need_skibidi(t_agent *dst, bool state);

// update_ite.c

uint64_t		get_recordi_ite(t_agent *src);
void			set_recordi_ite(t_agent *src);
void			set_agent_alive(t_agent *src, bool state);
bool			schrodinger_ite(t_agent *src);
bool			get_recordb(t_agent *src);

// update_time.c

uint64_t		get_recordt_start(t_agent *src);
void			set_recordt_start(t_agent *dst);
bool			schrodinger_time(t_agent *agent);

// update.c

void			set_bool(pthread_mutex_t *mutex, bool *dst, bool src);
bool			get_bool(pthread_mutex_t *mutex, bool *src);
void			set_uint64(pthread_mutex_t *mutex, uint64_t *dst,
					uint64_t src);
uint64_t		get_uint64(pthread_mutex_t *mutex, uint64_t *src);

// utils.c

size_t			ft_strlen(const char *str);

// write.c

size_t			ft_putnbr_fd(int n, int fd, const char *base, size_t digits);
void			write_args_die(t_agent *src);

#endif
