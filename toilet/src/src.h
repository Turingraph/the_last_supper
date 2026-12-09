#ifndef SRC_H
# define SRC_H

# include <unistd.h>
# include <stdbool.h>
# include <stdlib.h>
# include <pthread.h>
# include <stdint.h>
# include <sys/time.h>

typedef enum t_toilet_action
{
	E_TOILET,
	E_WAIT,
	E_EMBARRASS,
	E_GOOUT
}	t_toilet_action;

typedef struct t_toilet_user
{
	size_t			id;
	size_t			time_to_poop;
	size_t			time_to_wait;
	pthread_mutex_t	*toilet_lock;
	pthread_mutex_t	*update_lock;
	pthread_mutex_t	*printf_lock;
	bool			*is_continue;
	size_t			num_pth;
	size_t			*num_pth_toilet;
	size_t			last_time;
}	t_toilet_user;

// atoi.c

int				f_atoi(const char *src, bool *is_int, const char *base,
					size_t digits);
size_t			ft_putnbr_fd(int n, int fd, const char *base, size_t digits);

// create.c

t_toilet_user	*create_toilet_user_args(size_t queue_length,
					size_t time_to_poop, size_t time_to_wait, size_t *num_pth_toilet);
void			destroy_toilet_user_args(t_toilet_user *dst);

// string.c

size_t			f_strlen(const char *str);
int				f_abs(int x);

// time.c

u_int64_t		get_time(void);
void			wait_until(u_int64_t wakeup_time);
void			ft_usleep(uint64_t sleep_time);

// update_toilet.c

void			set_last_time(t_toilet_user *dst);
void			set_num_pth_toilet(t_toilet_user *dst);
size_t			get_num_pth_toilet(const t_toilet_user *dst);
bool			get_is_continue(const t_toilet_user *dst);
void			write_toilet_action(const t_toilet_user *dst, t_toilet_action mode, size_t time);
size_t			get_last_time(const t_toilet_user *dst);

// update.c

void			set_bool(pthread_mutex_t *mutex, bool *dst, bool src);
bool			get_bool(pthread_mutex_t *mutex, bool src);
void			set_size_t(pthread_mutex_t *mutex, size_t *dst, size_t src);
size_t			get_size_t(pthread_mutex_t *mutex, size_t src);

#endif
