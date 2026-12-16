#ifndef SKIBIDI_H
# define SKIBIDI_H

# include "../src/src.h"

/*
To Do Now
1.	create_agents_skibidi
2.	
*/

typedef struct t_skibidi
{
	pthread_mutex_t	*lock_skibidi;
	pthread_mutex_t	lock_urge;
	bool			urge;
}	t_skibidi;

// action.c

void	*action_skibidi_monitor(void *args);
void	*action_skibidi_reset(void *input);
void	*action_skibidi_agent(void *args);

// create.c

void	destroy_skibidi_arr(t_agent_arr *dst);
bool	add_skibidi_arr(t_agent_arr *dst);

// utils.c

bool	get_skibidi_urge(t_skibidi *src);
void	set_skibidi_urge(t_skibidi *src, bool state);
void	where_is_skibidi(t_agent *src, void *option);

#endif
