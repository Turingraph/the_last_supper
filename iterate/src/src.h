#ifndef SRC_H
# define SRC_H

# include <unistd.h>
# include <stdlib.h>
# include <stdbool.h>
# include <pthread.h>

typedef struct t_intarr
{
	size_t	length;
	int		*arr;
}	t_intarr;

typedef struct t_agent
{
	size_t				id;
	size_t				ite;
	size_t				max_ite;
	pthread_mutex_t		lock_ite;
	bool				alive;
	pthread_mutex_t		lock_alive;
	pthread_mutex_t		*lock_write;
}	t_agent;

typedef struct t_agent_arr
{
	size_t	length;
	t_agent	*arr;
}	t_agent_arr;

// action.c

void		*action_monitor(void *arg);
void		*action_agent(void *arg);

// atoi.c

int			f_atoi(const char *src, bool *is_int, const char *base, size_t digits);
t_intarr	destroy_intarr(t_intarr *dst);
t_intarr	create_intarr(size_t length, const char **str);

// create.c

t_agent_arr	destroy_agent_arr(t_agent_arr *dst);
t_agent_arr	create_agents(size_t length, const char **str);

// update_2.c

bool		get_agent_alive(t_agent *agent);
void		kill_agent(t_agent *agent);
size_t		get_agent_ite(t_agent *agent);
void		age_agent(t_agent *agent);

// update.c

void		set_bool(pthread_mutex_t *mutex, bool *dst, bool src);
bool		get_bool(pthread_mutex_t *mutex, bool *src);
void		set_size_t(pthread_mutex_t *mutex, size_t *dst, size_t src);
size_t		get_size_t(pthread_mutex_t *mutex, size_t *src);

// utils.c

size_t		ft_strlen(const char *str);

// write.c

size_t		ft_putnbr_fd(int n, int fd, const char *base, size_t digits);
void		write_args_hbd(t_agent *src);
void		write_args_die(t_agent *src);

#endif
