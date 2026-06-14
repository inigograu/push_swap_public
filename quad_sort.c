#include "push_swap.h"

static void	sort_quads(t_list **a, t_list **b, t_config *config, int *bucket)
{
	int	k;
	int	i;
	int	j;

	k = get_bucket_count(config);
	i = 0;
	j = bucket[0];
	while (i < k / 4)
	{
		while (j < bucket[1])
			j += insert_or_find(a, b, config, bucket);
		while (j < bucket[2])
			j += insert_or_find(a, b, config, bucket + 1);
		while (*a && j < bucket[3])
			j += insert_or_find(a, b, config, bucket + 2);
		i++;
		bucket += 4;
	}
}

static void	sort_triples(t_list **a, t_list **b, t_config *config, int *bucket)
{
	int	k;
	int	i;
	int	j;

	k = get_bucket_count(config);
	i = 0;
	j = bucket[0];
	while (i < k / 4)
	{
		while (j < bucket[1])
			j += insert_or_find(a, b, config, bucket);
		while (j < bucket[2])
			j += insert_or_find(a, b, config, bucket + 1);
		i++;
		bucket += 3;
	}
}

static void	sort_doubles(t_list **a, t_list **b, t_config *config, int *bucket)
{
	int	k;
	int	i;
	int	j;

	k = get_bucket_count(config);
	i = 0;
	j = 0;
	while (i < k / 2)
	{
		while (j < bucket[1])
			j += insert_or_find(a, b, config, bucket);
		i++;
		bucket += 2;
	}
}

void	quad_sort(t_list **a, t_list **b, t_config *config, int **buckets)
{
	sort_doubles(a, b, config, buckets[0]);
	sort_triples(a, b, config, buckets[1]);
	sort_quads(a, b, config, buckets[2]);
	push_back(a, b, config);
	return ;
}
