/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_prices.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 15:15:29 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/10 12:25:57 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	check_prices(t_list **a, t_list **b)
{
	int		size_a;
	int		size_b;
	t_list	*temp_a;

	temp_a = *a;
	size_a = ft_lstsize(*a);
	size_b = ft_lstsize(*b);
	while (temp_a)
	{
		if (temp_a->position <= (size_a / 2))
			temp_a->cost_a = temp_a->position;
		else
			temp_a->cost_a = -(size_a - temp_a->position);
		if (temp_a->target_node->position <= (size_b / 2))
			temp_a->cost_b = temp_a->target_node->position;
		else
			temp_a->cost_b = -(size_b - temp_a->target_node->position);
		temp_a = temp_a->next;
	}
}

static int	be_positive(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}

static int	get_price(int a, int b)
{
	if (a >= 0 && b >= 0)
	{
		if (a > b)
			return (a);
		return (b);
	}
	if (a <= 0 && b <= 0)
	{
		if (be_positive(a) > be_positive(b))
			return (be_positive(a));
		return (be_positive(b));
	}
	return (be_positive(a) + be_positive(b));
}

t_list	*find_cheapest(t_list **stack)
{
	t_list	*temp;
	t_list	*cheapest;
	int		max;		

	temp = *stack;
	cheapest = temp;
	max = 2147483647;
	while (temp)
	{
		if (get_price(temp->cost_a, temp->cost_b) < max)
		{
			max = get_price(temp->cost_a, temp->cost_b);
			cheapest = temp;
		}
		temp = temp->next;
	}
	return (cheapest);
}

void	double_rotation(t_list **a, t_list **b, t_config *config,
t_list *cheapest)
{
	while (cheapest->cost_a > 0 && cheapest->cost_b > 0)
	{
		rr(a, b, config);
		cheapest->cost_a--;
		cheapest->cost_b--;
	}
	while (cheapest->cost_a < 0 && cheapest->cost_b < 0)
	{
		rrr(a, b, config);
		cheapest->cost_a++;
		cheapest->cost_b++;
	}
}
