/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_turk.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/10 09:04:33 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/10 13:44:56 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	turk_sort(t_list **a, t_config *config)
{
	t_list	*b;

	if (ft_lstsize(*a) == 2)
	{
		sa(a, config);
		return ;
	}
	if (ft_lstsize(*a) == 3)
	{
		sort_three(a, config);
		return ;
	}
	b = NULL;
	pb(a, &b, config);
	pb(a, &b, config);
	while (ft_lstsize(*a) > 3)
	{
		create_positions(*a);
		create_positions(b);
		find_target(a, &b);
		check_prices(a, &b);
		push_cheap(a, &b, config, find_cheapest(a));
	}
	sort_three(a, config);
	back_to_a(a, &b, config);
	rotate_sorted(a, config);
}
