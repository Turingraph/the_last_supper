#ifndef PHILOS_H
# define PHILOS_H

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

// action.c

void			*action_philo_monitor(void *args);
void			*action_philo_agent(void *input);
void			*action_celibacy_agent(void *input);

// chakra.c

bool			get_iseat(t_3rd_chakra *src);
void			set_iseat(t_3rd_chakra *src, bool state);
void			concentrate_chakra(t_agent *src, t_3rd_chakra *forks,
					bool yinyang, bool breathin);

// create.c

void			destroy_32_chakra(t_agent_arr *dst);
t_agent_arr		create_agents_philo(size_t length, const char **str);

// write.c

void			write_philo_agent(t_agent *src, t_say_action act);
void			write_philo_wait(t_agent *src, void *option);

#endif
