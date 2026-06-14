/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/04 14:28:35 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/05 16:54:46 by igrau-y-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	bit_calculator(int size)
{
	int	bits;

	size = size -1;
	bits = 0;
	while (size > 0)
	{
		size = size >> 1;
		bits++;
	}
	return (bits);
}

int	is_sorted(t_list **a)
{
	t_list	*temp;

	temp = *a;
	while (temp && temp->next)
	{
		if (temp->content > temp->next->content)
			return (0);
		temp = temp->next;
	}
	return (1);
}

/*static void me_use_buckets_thanks_to_inigo(t_list **a, t_list **b, 
t_config* config)
{
	int buckets;
	int bucket_size;
	int current_bucket;
	int i;

	buckets = get_buckets(config);
	bucket_size = config->size / buckets;
	current_bucket = 0;
	while (current_bucket < buckets)
	{
		i = 0;
		while (i < config->size && *a)
		{
			if ((*a)->content < (current_bucket + 1) * bucket_size)
				pb(a, b, config);
			else
				ra(a, config);
			i++;
		}
		current_bucket++;
	}
	while (*b != NULL)
		pa(b, a, config);
}
*/
void	radix_sort(t_list **a, t_config *config)
{
	t_list	*b;
	int		lsd;
	int		max;
	int		i;

	b = NULL;
	lsd = 0;
	max = bit_calculator(config->size);
	while (lsd < max)
	{
		i = 0;
		while (i < config->size)
		{
			if ((((*a)->content >> lsd) & 1) == 0)
				pb(a, &b, config);
			else
				ra(a, config);
			i++;
		}
		while (b != NULL)
			pa(&b, a, config);
		if (is_sorted(a) && b == NULL)
			break ;
		lsd++;
	}
}
