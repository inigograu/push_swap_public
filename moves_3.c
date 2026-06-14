/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves_3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: igrau-y- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 14:42:48 by igrau-y-          #+#    #+#             */
/*   Updated: 2026/06/10 11:10:21 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ss(t_list **a, t_list **b, t_config *config)
{
	t_list	*first;
	t_list	*second;

	if (!a || !(*a) || !(*a)->next || !b || !(*b) || !(*b)->next)
		return ;
	first = *a;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*a = second;
	first = *b;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*b = second;
	if (config)
	{
		config->ss++;
		config->total_ops++;
	}
	write(1, "ss\n", 3);
	return ;
}

void	rr(t_list **a, t_list **b, t_config *config)
{
	t_list	*first;
	t_list	*last;

	if (!a || !*a ||!(*a)->next || !b || !(*b) || !(*b)->next)
		return ;
	first = *a;
	*a = first->next;
	last = *a;
	while (last && last->next)
		last = last->next;
	last->next = first;
	first->next = NULL;
	first = *b;
	*b = first->next;
	last = *b;
	while (last && last->next)
		last = last->next;
	last->next = first;
	first->next = NULL;
	if (config)
		config->rr++;
	if (config)
		config->total_ops++;
	write(1, "rr\n", 3);
	return ;
}

static void	reverse_rotate_stack(t_list **stack)
{
	t_list	*last;
	t_list	*pre_last;

	last = *stack;
	while ((last->next)->next)
		last = last->next;
	pre_last = last;
	last = last->next;
	pre_last->next = NULL;
	last->next = *stack;
	*stack = last;
}

void	rrr(t_list **a, t_list **b, t_config *config)
{
	if (!a || !(*a) || !(*a)->next || !b || !(*b) || !(*b)->next)
		return ;
	reverse_rotate_stack(a);
	reverse_rotate_stack(b);
	if (config)
	{
		config->rrr++;
		config->total_ops++;
	}
	write(1, "rrr\n", 4);
	return ;
}
