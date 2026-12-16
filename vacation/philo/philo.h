#ifndef PHILO_H
# define PHILO_H

# include "../src/src.h"

typedef enum t_say_action
{
	SAY_DIE,
	SAY_EAT,
	SAY_FORK_LEFT,
	SAY_FORK_RIGHT,
	SAY_SLEEP,
	SAY_THINK,
}	t_say_action;

typedef struct t_3rd_chakra
{
	pthread_mutex_t	*fork_left;
	pthread_mutex_t	*fork_right;
	bool			iseat;
	pthread_mutex_t	lock_iseat;
}	t_3rd_chakra;

// chakra.c

bool			get_iseat(t_agent *src);
void			set_iseat(t_agent *src, bool state);
void			concentrate_chakra(t_3rd_chakra *src,
					bool yinyang, bool breathin);

#endif
