/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-hana <iel-hana@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:23:21 by iel-hana          #+#    #+#             */
/*   Updated: 2026/12/01 10:23:28 by iel-hana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	find_min_index(int *a, int n)
{
	int	i;
	int	min;

	i = 1;
	min = 0;
	while (i < n)
	{
		if (a[i] < a[min])
			min = i;
		i++;
	}
	return (min);
}

static void	move_min_to_top(int *a, int n, int min)
{
	if (min <= n / 2)
	{
		while (min > 0)
		{
			ra(a, n);
			min--;
		}
	}
	else
	{
		while (min < n)
		{
			rra(a, n);
			min++;
		}
	}
}

void	small_sort(int *a, int *na, int *b, int *nb)
{
	int	min;

	if (*na < 2)
		return ;
	while (*na > 2)
	{
		min = find_min_index(a, *na);
		move_min_to_top(a, *na, min);
		pb(a, na, b, nb);
	}
	if (a[0] > a[1])
		ra(a, *na);
	while (*nb > 0)
		pa(a, na, b, nb);
}
