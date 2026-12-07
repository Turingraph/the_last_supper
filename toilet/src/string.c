/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: phsottat <phsottat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 12:43:25 by phsottat          #+#    #+#             */
/*   Updated: 2026/12/07 12:19:58 by phsottat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "src.h"

/**
 * Return the length of a null-terminated string.
 * Returns 0 if str is NULL.
 *
 * time/space: O(n) / O(1)
 *
 * status: public api
 *
 * @param str string to measure
 * 
 * @return number of characters in str, excluding the terminating '\0'
 */
size_t	f_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str != NULL && *str != '\0')
	{
		i += 1;
		str += 1;
	}
	return (i);
}

int	f_abs(int x)
{
	if (x <= 0)
		return (-1 * x + 1);
	return (x);
}
