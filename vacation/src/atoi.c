#include "src.h"

// time : O(n)
// space: O(1)
size_t	f_atoonei(char c, const char *base, bool *is_int)
{
	size_t	i;
	char	big_c;

	big_c = c;
	if (c >= 'a' && c <= 'z')
		big_c = c - 'a' + 'A';
	if (c >= 'A' && c <= 'Z')
		big_c = c + 'a' - 'A';
	i = 0;
	while (*base != '\0' && *base != c && *base != big_c
		&& *base != '-' && *base != '+')
	{
		base += 1;
		i += 1;
	}
	if (*base == '\0' || *base == '-' || *base == '+')
	{
		if (is_int != NULL)
			*is_int = false;
		return (0);
	}
	return (i);
}

// time : O(1)
// space: O(1)
long int	f_atolongi(const char *src,
	bool *is_int, const char *base, size_t digits)
{
	long int	y;
	size_t		i;

	if (digits == 0)
		digits = ft_strlen(src);
	i = 0;
	y = 0;
	while ((is_int == NULL || *is_int != false) && *src != '\0' && i < digits)
	{
		y += (long int)f_atoonei(*src, base, is_int);
		if (is_int != NULL && *is_int == false)
			return (-1);
		y *= ft_strlen(base);
		src += 1;
		i += 1;
	}
	y /= ft_strlen(base);
	return (y);
}

/**
 * Convert a string representing an integer in a given base.
 *
 * A leading '-' is interpreted as a negative sign.
 * The resulting value must fit within the range of an int.
 *
 * time/space: O(1) / O(1)
 * 
 * status: public api
 *
 * @param src the string to convert
 * @param is_int set to false if conversion fails
 * @param base the numeric base used for conversion
 * @param digits maximum number of characters to convert
 *
 * @return converted integer, or -1 if conversion fails or overflows
 */
int	f_atoi(const char *src, bool *is_int, const char *base, size_t digits)
{
	long int	y;
	size_t		sign;

	if (src == NULL || base == NULL)
	{
		if (is_int != NULL)
			*is_int = false;
		return (0);
	}
	if (src[0] == '0' && src[1] == '\0')
		return (0);
	sign = 0;
	if (src[sign] == '-')
		sign = 1;
	y = f_atolongi(src + sign, is_int, base, digits - sign);
	if (sign == 1)
		y *= -1;
	if (y < -2147483648 || y > 2147483647)
	{
		if (is_int != NULL)
			*is_int = false;
		return (-1);
	}
	return ((int) y);
}

t_intarr	destroy_intarr(t_intarr *dst)
{
	t_intarr	out;

	out.length = 0;
	out.arr = NULL;
	if (dst == NULL)
		return (out);
	free(dst->arr);
	dst->arr = NULL;
	dst->length = 0;
	return (*dst);
}

t_intarr	create_intarr(size_t length, const char **str, bool is_positive_only)
{
	t_intarr	dst;
	bool		isint;
	size_t		i;

	dst.arr = NULL;
	dst.length = 0;
	if (str == NULL || length == 0)
		return (dst);
	dst.arr = malloc(sizeof(int) * length);
	if (dst.arr == NULL)
		return (dst);
	dst.length = length;
	isint = true;
	i = 0;
	while (i < length)
	{
		dst.arr[i] = f_atoi(str[i], &isint, "0123456789", ft_strlen(str[i]));
		if (!isint || (is_positive_only == true && dst.arr[i] < 0))
			return (destroy_intarr(&dst));
		i += 1;
	}
	return (dst);
}
