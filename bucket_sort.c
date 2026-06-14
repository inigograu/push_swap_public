#include "push_swap.h"

static int	*get_buckets(t_config *config, int k)
{
	int	remainder;
	int	n;
	int	*buckets;
	int	i;
	int	prev;

	remainder = config->size % 2 + config->size % k;
	n = config->size - (config->size % 2);
	buckets = malloc(2 * k * sizeof(int));
	if (!buckets)
		return (NULL);
	buckets[0] = 0;
	buckets[1] = n / k + remainder;
	prev = buckets[1];
	i = 2;
	while (i < 2 * k)
	{
		buckets[i] = prev;
		buckets[i + 1] = prev + n / k;
		prev = buckets[i + 1];
		i += 2;
	}
	return (buckets);
}

static void	square_sort(t_list **a, t_list **b, t_config *config, int *buckets)
{
	int	k;
	int	i;
	int	j;

	k = get_bucket_count(config);
	k -= k % 2;
	i = 0;
	j = 0;
	while (i < k)
	{
		while (j < buckets[1])
		{
			if (!(*a))
				break ;
			if ((*a)->content >= buckets[0] && (*a)->content < buckets[1])
				j += insert_element(a, b, config);
			else
				rotate_smart(a, config, buckets[0], buckets[1]);
		}
		i++;
		buckets += 2;
	}
	push_back(a, b, config);
}

int	bucket_sort(t_list **a, t_config *config)
{
	t_list	*b;
	int		k;
	int		*buckets;
	int		**quad_buckets;

	b = NULL;
	k = get_bucket_count(config);
	if (config->size < 40)
	{
		k -= k % 2;
		buckets = get_buckets(config, k);
		if (!buckets)
			return (0);
		square_sort(a, &b, config, buckets);
		return (free(buckets), 1);
	}
	k -= k % 4;
	quad_buckets = get_quad_buckets(config, k);
	if (!quad_buckets)
		return (0);
	quad_sort(a, &b, config, quad_buckets);
	free(quad_buckets[0]);
	free(quad_buckets[1]);
	free(quad_buckets[2]);
	return (free(quad_buckets), 1);
}
