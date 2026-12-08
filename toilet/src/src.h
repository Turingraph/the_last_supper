#ifndef SRC_H
# define SRC_H

# include <unistd.h>
# include <stdbool.h>
# include <stdlib.h>
# include <pthread.h>

typedef struct t_toilet_time
{
	size_t	time_to_poop;
	size_t	time_to_free;
	size_t	time_to_wait;
}	t_toilet_time;

typedef struct t_toilet_user
{
	size_t			id;
	t_toilet_time	toilet_time;
	pthread_mutex_t	*mutex;
	bool			*is_continue;
}	t_toilet_user;

// atoi.c

int				f_atoi(const char *src, bool *is_int, const char *base,
					size_t digits);
size_t			ft_putnbr_fd(int n, int fd, const char *base, size_t digits);

// create.c

void			destroy_toilet_user_args(t_toilet_user *dst);
t_toilet_user	*create_toilet_user_args(size_t queue_length,
					size_t time_to_poop, size_t time_to_free,
					size_t time_to_wait);

// sleep.c

long long		ft_get_time(void);
void			ft_sleep(long long time);

// string.c

size_t			f_strlen(const char *str);
int				f_abs(int x);

// update.c

void			set_bool(pthread_mutex_t *mutex, bool *dst, bool src);
bool			get_bool(pthread_mutex_t *mutex, bool src);
void			set_long(pthread_mutex_t *mutex, long *dst, long src);
long			get_long(pthread_mutex_t *mutex, long src);
void			write_pthstr(pthread_mutex_t *mutex, const char *str, int fd);

#endif
