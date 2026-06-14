/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: igrau-y- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/21 12:18:14 by igrau-y-          #+#    #+#             */
/*   Updated: 2026/06/10 11:09:42 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	pa(t_list **b, t_list **a, t_config *config)
{
	t_list	*tmp;

	if (!b || !(*b))
		return ;
	tmp = *b;
	*b = (*b)->next;
	if (!(*a))
	{
		*a = tmp;
		(*a)->next = NULL;
	}
	else
		ft_lstadd_front(a, tmp);
	write(1, "pa\n", 3);
	if (config)
	{
		config->pa++;
		config->total_ops++;
	}
	return ;
}

void	pb(t_list **a, t_list **b, t_config *config)
{
	t_list	*tmp;

	if (!a || !(*a))
		return ;
	tmp = *a;
	*a = (*a)->next;
	if (!(*b))
	{
		*b = tmp;
		(*b)->next = NULL;
	}
	else
		ft_lstadd_front(b, tmp);
	write(1, "pb\n", 3);
	if (config)
	{
		config->pb++;
		config->total_ops++;
	}
	return ;
}

void	sa(t_list **a, t_config *config)
{
	t_list	*first;
	t_list	*second;

	if (!a || !(*a) || !(*a)->next)
		return ;
	first = *a;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*a = second;
	write(1, "sa\n", 3);
	if (config)
	{
		config->sa++;
		config->total_ops++;
	}
	return ;
}

void	sb(t_list **b, t_config *config)
{
	t_list	*first;
	t_list	*second;

	if (!b || !(*b) || !(*b)->next)
		return ;
	first = *b;
	second = first->next;
	first->next = second->next;
	second->next = first;
	*b = second;
	write(1, "sb\n", 3);
	if (config)
	{
		config->sb++;
		config->total_ops++;
	}
	return ;
}
