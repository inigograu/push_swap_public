/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_moves.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/08 14:43:59 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/10 10:48:35 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push_cheap(t_list **a, t_list **b, t_config *config, t_list *cheapest)
{
	double_rotation(a, b, config, cheapest);
	while (cheapest->cost_a > 0)
	{
		ra(a, config);
		cheapest->cost_a--;
	}
	while (cheapest->cost_a < 0)
	{
		rra(a, config);
		cheapest->cost_a++;
	}
	while (cheapest->cost_b > 0)
	{
		rb(b, config);
		cheapest->cost_b--;
	}
	while (cheapest->cost_b < 0)
	{
		rrb(b, config);
		cheapest->cost_b++;
	}
	pb(a, b, config);
	create_positions(*a);
	create_positions(*b);
}

static t_list	*find_min_node(t_list *stack)
{
	t_list	*min_node;
	int		match;

	min_node = NULL;
	match = 2147483647;
	while (stack)
	{
		if (stack->content < match)
		{
			match = stack->content;
			min_node = stack;
		}
		stack = stack->next;
	}
	return (min_node);
}

static t_list	*get_target_in_a(t_list *b, t_list *a)
{
	t_list	*temp_a;
	t_list	*target_node;
	int		match;

	temp_a = a;
	target_node = NULL;
	match = 2147483647;
	while (temp_a)
	{
		if (temp_a->content > b->content && temp_a->content < match)
		{
			match = temp_a->content;
			target_node = temp_a;
		}
		temp_a = temp_a->next;
	}
	if (target_node == NULL)
		target_node = find_min_node(a);
	return (target_node);
}

void	back_to_a(t_list **a, t_list **b, t_config *config)
{
	t_list	*target_node;
	int		size_a;

	size_a = ft_lstsize(*a);
	while (*b)
	{
		create_positions(*a);
		create_positions(*b);
		(*b)->target_node = get_target_in_a(*b, *a);
		target_node = (*b)->target_node;
		size_a = ft_lstsize(*a);
		while (target_node->position != 0)
		{
			if (target_node->position <= (size_a / 2))
				ra(a, config);
			else
				rra(a, config);
			create_positions(*a);
			create_positions(*b);
		}
		pa(b, a, config);
	}
}

void	rotate_sorted(t_list **a, t_config *config)
{
	t_list	*min;
	int		size_a;

	create_positions(*a);
	size_a = ft_lstsize(*a);
	min = find_min_node(*a);
	while (min->position != 0)
	{
		if (min->position <= (size_a / 2))
			ra(a, config);
		else
			rra(a, config);
		create_positions(*a);
	}
}
