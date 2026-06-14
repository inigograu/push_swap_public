/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_little.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 10:06:51 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/10 12:41:15 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_list **a, t_config *config)
{
	if ((*a)->number > (*a)->next->number
		&& (*a)->number < (*a)->next->next->number)
		sa(a, config);
	else if ((*a)->number > (*a)->next->number
		&& (*a)->next->number > (*a)->next->next->number)
	{
		ra(a, config);
		sa(a, config);
	}
	else if ((*a)->number > (*a)->next->number
		&& (*a)->next->number < (*a)->next->next->number)
		ra(a, config);
	else if ((*a)->number < (*a)->next->number
		&& (*a)->number > (*a)->next->next->number)
		rra(a, config);
	else
	{
		sa(a, config);
		ra(a, config);
	}
	return ;
}

void	sort_four(t_list **a, t_config *config)
{
	t_list	*b;
	int		i;

	b = NULL;
	i = 0;
	while (i < config->size)
	{
		if ((*a)->content == 0 || (*a)->content == 1)
			pb(a, &b, config);
		else
			ra(a, config);
		i++;
	}
	if ((*a)->content > (*a)->next->content)
		sa(a, config);
	if (b->content < b->next->content)
		sb(&b, config);
	pa(&b, a, config);
	pa(&b, a, config);
	return ;
}

void	sort_five(t_list **a, t_config *config)
{
	t_list	*b;

	b = NULL;
	while (ft_lstsize(*a) > 4)
	{
		if ((*a)->content == 0)
			pb(a, &b, config);
		else
			ra(a, config);
	}
	while (ft_lstsize(*a) > 3)
	{
		if ((*a)->content == 1)
			pb(a, &b, config);
		else
			ra(a, config);
	}
	sort_three(a, config);
	if (b->content < b->next->content)
		sb(&b, config);
	pa(&b, a, config);
	pa(&b, a, config);
	return ;
}
