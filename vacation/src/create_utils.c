#include "src.h"

t_recordb	*create_recordb(bool state)
{
	t_recordb	*dst;

	dst = malloc(sizeof(t_recordb));
	if (!dst)
		return (dst);
	pthread_mutex_init(&dst->lock, NULL);
	dst->state = state;
	return (dst);
}
