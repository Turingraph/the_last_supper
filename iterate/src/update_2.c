#include "src.h"

// lock_alive, alive
bool	get_agent_alive(t_agent *agent)
{
	if (agent == NULL)
		return (false);
	return (get_bool(&agent->lock_alive, &agent->alive));
}

// lock_alive, alive, false
void	kill_agent(t_agent *agent)
{
	if (agent == NULL)
		return ;
	set_bool(&agent->lock_alive, &agent->alive, false);
}

// lock_ite, ite
size_t	get_agent_ite(t_agent *agent)
{
	if (agent == NULL)
		return (0);
	return (get_size_t(&agent->lock_ite, &agent->ite));
}

// lock_ite, ite, ite + 1
void	age_agent(t_agent *agent)
{
	if (agent == NULL)
		return ;
	set_size_t(&agent->lock_ite, &agent->ite, agent->ite + 1);
}
