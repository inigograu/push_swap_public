/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/27 14:22:37 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/05 15:02:10 by igrau-y-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(int *numbers_input, int size)
{
	int	mistakes;
	int	total_pairs;
	int	i;
	int	j;

	mistakes = 0;
	i = 0;
	if (size < 2)
		return (0.00);
	while (i < size - 1)
	{
		j = i + 1;
		while (j < size)
		{
			if (numbers_input[i] > numbers_input[j])
				mistakes += 1;
			j++;
		}
		i++;
	}
	total_pairs = (size * (size - 1)) / 2;
	return ((double)mistakes / total_pairs);
}

// strategy routing as a consequence of disorder will go here
/* BENCH !!!!
 The optional benchmark mode (--bench) must display, after sorting:
◦ The computed disorder (% with two decimals).
◦ The name of the strategy used and its theoretical complexity class.
◦ The total number of operations.
◦ The count of each operation type (sa, sb, ss, pa, pb, ra, rb, rr, rra, rrb,
rrr)
*/
// ADAPTIVE STRATEGY!!!
/*
void	adaptive(t_config *config, int *numbers_input, int size)
{
	float	disorder;

	disorder = compute_disorder(numbers_input, size);
	if (disorder < 0.2)
		simple_sort();
	else if (disorder >= 0.2 && disorder < 0.5)
		bucket_sort();
	else if (disorder >= 0.5)
		radix_sort();
}*/
