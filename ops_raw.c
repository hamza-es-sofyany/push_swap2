/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_raw.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iel-hana <iel-hana@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 13:07:17 by iel-hana          #+#    #+#             */
/*   Updated: 2026/11/30 13:18:57 by iel-hana         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push(int *from, int *nfrom, int *to, int *nto)
{
	int	i;

	if (!*nfrom)
		return ;
	i = *nto;
	while (i > 0)
	{
		to[i] = to[i - 1];
		i--;
	}
	to[0] = from[0];
	(*nto)++;
	i = 0;
	while (i < *nfrom - 1)
	{
		from[i] = from[i + 1];
		i++;
	}
	(*nfrom)--;
}

void	rotate(int *s, int n)
{
	int	first;
	int	i;

	if (n < 2)
		return ;
	first = s[0];
	i = 0;
	while (i < n - 1)
	{
		s[i] = s[i + 1];
		i++;
	}
	s[n - 1] = first;
}

void	rev_rotate(int *s, int n)
{
	int	last;
	int	i;

	if (n < 2)
		return ;
	last = s[n - 1];
	i = n - 1;
	while (i > 0)
	{
		s[i] = s[i - 1];
		i--;
	}
	s[0] = last;
}

void	pa(int *a, int *na, int *b, int *nb)
{
	if (*nb == 0)
		return ;
	push(b, nb, a, na);
	write(1, "pa\n", 3);
	benchmark_record(op_pa);
}
