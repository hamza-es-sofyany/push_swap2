/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hes-sofy <hes-sofy>                        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 14:08:55 by iel-hana          #+#    #+#             */
/*   Updated: 2026/12/02 18:02:24 by hes-sofy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	is_space(char c)
{
	return (c == ' ' || (c >= '\t' && c <= '\r'));
}

static int	antidup(int *a, int n, int value)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (a[i] == value)
			return (0);
		i++;
	}
	return (1);
}

static int	read_digits(char **s, long *n, long limit)
{
	int	digit;

	if (**s < '0' || **s > '9')
		return (0);
	while (**s >= '0' && **s <= '9')
	{
		digit = **s - '0';
		if (*n > (limit - digit) / 10)
			return (0);
		*n = *n * 10 + digit;
		(*s)++;
	}
	return (1);
}

static int	read_num(char **s, long *n)
{
	int	sign;
	long	limit;

	sign = 1;
	*n = 0;
	if (**s == '-' || **s == '+')
	{
		if (**s == '-')
			sign = -1;
		(*s)++;
	}
	limit = INT_MAX;
	if (sign < 0)
		limit = -(long)INT_MIN;
	if (!read_digits(s, n, limit))
		return (0);
	*n *= sign;
	return (1);
}

int	parsing(char *s, int *a, int *n)
{
	long	num;
	int		start;

	start = *n;
	while (*s)
	{
		while (is_space(*s))
			s++;
		if (!*s)
			break ;
		if (!read_num(&s, &num))
			return (0);
		if (*s && !is_space(*s))
			return (0);
		if (!antidup(a, *n, (int)num))
			return (0);
		a[(*n)++] = (int)num;
	}
	return (*n > start);
}
