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

typedef struct t_record_time
{
	u_int64_t	start;
	u_int64_t	last;
	u_int64_t	max_wait;
}	t_record_time;

typedef struct t_record_ite
{
	u_int64_t	ite;
	u_int64_t	max_ite;
}	t_record_ite;

struct	s_lock;

typedef struct t_agent
{
	size_t			id;
	bool			alive;
	pthread_mutex_t	lock_alive;
	pthread_mutex_t	lock_time;
	pthread_mutex_t	lock_ite;
	t_record_time	record_time;
	t_record_ite	record_ite;
	struct s_lock	*lock;
}	t_agent;

typedef struct t_agents_arr
{
	size_t		length;
	t_agent		*arr;
}	t_agents_arr;

typedef struct s_lock
{
	pthread_mutex_t	lock_write;
	t_agents_arr	arr;
}	t_lock;

// action.c

void			*action_lock(void *input);
void			*action_agent(void *input);

// atoi.c

int				f_atoi(const char *src, bool *is_int,
					const char *base, size_t digits);
t_intarr		destroy_intarr(t_intarr *dst);
t_intarr		create_intarr(size_t length, const char **str);

// create.c

t_agents_arr	destroy_agents_arr(t_agents_arr *dst);
t_agents_arr	create_agents(size_t length, const char **str);

// time.c

void			wait_until(u_int64_t wakeup_time);
void			ft_usleep(uint64_t sleep_time);
u_int64_t		get_time(void);

// update_ite.c

u_int64_t		get_agent_ite(t_agent *src);
void			set_agent_ite(t_agent *src);
bool			schrodinger_ite(t_agent *src);
bool			schrodinger_alive(t_agent *src);
void			set_agent_alive(t_agent *src, bool state);

// update_time.c

u_int64_t		get_time_start(t_agent *src);
u_int64_t		get_time_last(t_agent *src);
void			set_time_start(t_agent *dst);
void			set_time_last(t_agent *dst);
bool			schrodinger_time(t_agent *agent);

// update.c

void			set_bool(pthread_mutex_t *mutex, bool *dst, bool src);
bool			get_bool(pthread_mutex_t *mutex, bool src);
void			set_uint64(pthread_mutex_t *mutex, u_int64_t *dst,
					u_int64_t src);
u_int64_t		get_uint64(pthread_mutex_t *mutex, u_int64_t src);

// utils.c

size_t			ft_strlen(const char *str);

// write.c

size_t			ft_putnbr_fd(int n, int fd, const char *base, size_t digits);
void			write_args_results(t_agent *src, size_t ith, size_t wait);
void			write_args_die(t_agent *src);

#endif
