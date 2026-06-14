/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 09:48:07 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/10 11:10:04 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ra(t_list **a, t_config *config)
{
	t_list	*first;
	t_list	*last;

	if (!a || !*a ||!(*a)->next)
		return ;
	first = *a;
	*a = first->next;
	last = *a;
	while (last && last->next)
		last = last->next;
	last->next = first;
	first->next = NULL;
	write(1, "ra\n", 3);
	if (config)
	{
		config->ra++;
		config->total_ops++;
	}
	return ;
}

void	rb(t_list **b, t_config *config)
{
	t_list	*first;
	t_list	*last;

	if (!b || !(*b) || !(*b)->next)
		return ;
	first = *b;
	*b = first->next;
	last = *b;
	while (last && last->next)
		last = last->next;
	last->next = first;
	first->next = NULL;
	write(1, "rb\n", 3);
	if (config)
	{
		config->rb++;
		config->total_ops++;
	}
	return ;
}

void	rra(t_list **a, t_config *config)
{
	t_list	*last;
	t_list	*pre_last;

	if (!a || !(*a) || !(*a)->next)
		return ;
	last = *a;
	while ((last->next)->next)
		last = last->next;
	pre_last = last;
	last = last->next;
	pre_last->next = NULL;
	last->next = *a;
	*a = last;
	write(1, "rra\n", 4);
	if (config)
	{
		config->rra++;
		config->total_ops++;
	}
	return ;
}

void	rrb(t_list **b, t_config *config)
{
	t_list	*last;
	t_list	*pre_last;

	if (!b || !(*b) || !(*b)->next)
		return ;
	last = *b;
	while ((last->next)->next)
		last = last->next;
	pre_last = last;
	last = last->next;
	pre_last->next = NULL;
	last->next = *b;
	*b = last;
	write(1, "rrb\n", 4);
	if (config)
	{
		config->rrb++;
		config->total_ops++;
	}
	return ;
}
