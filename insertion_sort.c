/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: igrau-y- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 15:05:35 by igrau-y-          #+#    #+#             */
/*   Updated: 2026/06/11 16:23:59 by igrau-y-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_back(t_list **a, t_list **b, t_config *config)
{
	int	i;

	i = 0;
	while (i < config->size)
	{
		pa(b, a, config);
		i++;
	}
}

void	find_position(t_list **a, t_list **b, t_config *config, const int max)
{
	int	i;
	int	b_size;

	i = 0;
	while ((*b)->content > (*a)->content)
	{
		rb(b, config);
		i++;
	}
	pb(a, b, config);
	b_size = ft_lstsize(*b);
	while ((*b)->content != max && i > b_size / 2)
		rb(b, config);
	while ((*b)->content != max)
		rrb(b, config);
}

int	insert_element(t_list **a, t_list **b, t_config *config)
{
	static int	min;
	static int	max;

	if (!(*b))
	{
		min = (*a)->content;
		max = (*a)->content;
		pb(a, b, config);
		return (1);
	}
	if ((*a)->content < min)
	{
		min = (*a)->content;
		pb(a, b, config);
		rb(b, config);
		return (1);
	}
	if ((*a)->content > max)
	{
		max = (*a)->content;
		pb(a, b, config);
		return (1);
	}
	find_position(a, b, config, max);
	return (1);
}

void	simple_sort(t_list **a, t_config *config)
{
	t_list	*b;
	int		i;

	b = NULL;
	i = 0;
	while (i < config->size)
		i += insert_element(a, &b, config);
	push_back(a, &b, config);
}
