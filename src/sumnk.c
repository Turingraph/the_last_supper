#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

typedef struct t_args
{
	size_t			*max;
	int				*y;
	pthread_mutex_t *mutex;
}	t_args;

void	ft_putnbr_fd(int n, int fd)
{
	char		coof;
	const int	max_int = 2147483647;
	const int	min_int = -2147483648;

	if (n <= min_int)
		write(fd, "-2147483648", 11);
	else if (n < 0)
	{
		n = -n;
		write(fd, "-", 1);
		ft_putnbr_fd(n, fd);
	}
	else if (n <= 9)
	{
		coof = '0' + n;
		write(fd, &coof, 1);
	}
	else if (n <= max_int)
	{
		ft_putnbr_fd(n / 10, fd);
		ft_putnbr_fd(n % 10, fd);
	}
}

void	*pthread_action(void *args)
{
	t_args	*input;
	size_t	i;
	size_t	max;

	input = (t_args *)args;
	max = *(input->max);
	i = 0;
	while (i < max)
	{
		pthread_mutex_lock(input->mutex);
		input->y[0] += (int)1;
		pthread_mutex_unlock(input->mutex);
		i += 1;
	}
	return (NULL);
}

void	init_argarr(t_args *argarr, size_t num_pth, size_t mode, void *input)
{
	size_t	i;

	if (num_pth == 0 || argarr == NULL)
		return ;
	i = 0;
	while (i < num_pth)
	{
		if (mode == 0)
			argarr[i].max = (size_t *)(input);
		if (mode == 1)
			argarr[i].y = (int *)(input);
		if (mode == 2)
			argarr[i].mutex = (pthread_mutex_t *)(input);
		i += 1;
	}
}

int	write_result(int a, int b, int c)
{
	ft_putnbr_fd(a, 1);
	write(1, " * ", 3);
	ft_putnbr_fd(b, 1);
	write(1, " = ", 3);
	ft_putnbr_fd(c, 1);
	write(1, "\n", 1);
	return (0);
}

int	pthread_main(t_args *argarr, pthread_t *ptharr, size_t num_pth, size_t num_ite)
{
	pthread_mutex_t	mutex;
	int				y;
	size_t			i;

	init_argarr(argarr, num_pth, 0, &num_ite);
	y = 0;
	init_argarr(argarr, num_pth, 1, &y);
	pthread_mutex_init(&mutex, NULL);
	init_argarr(argarr, num_pth, 2, &mutex);
	i = 0;
	while (i < num_pth)
	{
		pthread_create(ptharr + i, NULL, pthread_action, argarr + i);
		i += 1;
	}
	i = 0;
	while (i < num_pth)
	{
		pthread_join(ptharr[i], NULL);
		i += 1;
	}
	free(argarr);
	free(ptharr);
	write_result(num_ite, num_pth, y);
	pthread_mutex_destroy(&mutex);
	return (0);
}

int	main(int len, char **str)
{
	int			num_pth;
	int			num_ite;
	t_args		*argarr;
	pthread_t	*ptharr;

	if (len != 3)
		return (0);
	num_pth = atoi(str[1]);
	num_ite = atoi(str[2]);
	if (num_pth <= 1 || num_pth > 20 || num_ite <= 0)
		return (0);
	ptharr = malloc(sizeof(pthread_t) * num_pth);
	if (ptharr == NULL)
		return (2);
	argarr = malloc(sizeof(t_args) * num_pth);
	if (argarr == NULL)
	{
		free(argarr);
		return (2);
	}
	return (pthread_main(argarr, ptharr, (size_t)num_pth, (size_t)num_ite));
}

/*
cc -Wall -Wextra -Werror sumnk.c
valgrind --leak-check=full --show-leak-kinds=all ./a.out 10 200000

cc -Wall -Wextra -Werror -g -fsanitize=thread sumnk.c -pthread -o sumnk
valgrind --tool=helgrind ./sumnk 10 200000
*/
