/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_target.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 16:27:11 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/10 08:48:20 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	create_positions(t_list *stack)
{
	int	pos;

	pos = 0;
	while (stack)
	{
		stack->position = pos;
		pos++;
		stack = stack->next;
	}
}

t_list	*find_max_node(t_list *stack)
{
	t_list	*max_node;
	int		match;

	max_node = NULL;
	match = -1;
	while (stack)
	{
		if (stack->content > match)
		{
			match = stack->content;
			max_node = stack;
		}
		stack = stack->next;
	}
	return (max_node);
}

static t_list	*get_target(t_list *a, t_list **b)
{
	t_list	*temp_b;
	t_list	*target_node;
	int		match;

	temp_b = *b;
	target_node = NULL;
	match = -1;
	while (temp_b)
	{
		if (temp_b->content < a->content && temp_b->content > match)
		{
			match = temp_b->content;
			target_node = temp_b;
		}
		temp_b = temp_b->next;
	}
	if (target_node == NULL)
		target_node = find_max_node(*b);
	return (target_node);
}

t_list	*find_target(t_list **a, t_list **b)
{
	t_list	*temp_a;
	t_list	*target;

	create_positions(*a);
	create_positions(*b);
	temp_a = *a;
	while (temp_a)
	{
		target = get_target(temp_a, b);
		temp_a->target_node = target;
		temp_a = temp_a->next;
	}
	return (target);
}
