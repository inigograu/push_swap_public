/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion_sort_helpers.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: igrau-y- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/29 14:20:26 by igrau-y-          #+#    #+#             */
/*   Updated: 2026/06/11 16:10:19 by igrau-y-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_bucket_count(t_config *config)
{
	int	buckets;

	if (config->size <= 0)
		return (0);
	if (config->size == 1)
		return (1);
	buckets = 1;
	while (buckets * buckets < config->size)
		buckets++;
	return (buckets);
}

int	insert_or_find(t_list **a, t_list **b, t_config *config, int *bucket)
{
	if ((*a)->content >= bucket[0] && (*a)->content < bucket[1])
		return (insert_element(a, b, config));
	rotate_smart(a, config, bucket[0], bucket[1]);
	return (0);
}

int	get_dist_bot(t_list **a, int min, int max)
{
	int		dist;
	int		last_pos;
	t_list	*trav;

	dist = 0;
	trav = *a;
	last_pos = -1;
	while (trav)
	{
		if (trav->content >= min && trav->content < max)
			last_pos = dist;
		dist++;
		trav = trav->next;
	}
	return (last_pos);
}

int	get_dist_top(t_list **a, int min, int max)
{
	int		dist;
	t_list	*trav;

	dist = 0;
	trav = *a;
	while (trav)
	{
		if (trav->content >= min && trav->content < max)
			break ;
		dist++;
		trav = trav->next;
	}
	return (dist);
}

void	rotate_smart(t_list **a, t_config *config, int min, int max)
{
	int	from_top;
	int	from_bot;
	int	i;

	from_top = get_dist_top(a, min, max);
	from_bot = get_dist_bot(a, min, max);
	i = 0;
	if (from_top <= (ft_lstsize(*a) - from_bot))
	{
		while (i < from_top)
		{
			ra(a, config);
			i++;
		}
	}
	else
	{
		while (i < ft_lstsize(*a) - from_bot)
		{
			rra(a, config);
			i++;
		}
	}
}
