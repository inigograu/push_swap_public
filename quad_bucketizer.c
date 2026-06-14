#include "push_swap.h"
#include <stdio.h>
#include <stdlib.h>

static void	populate_doubles(int *doubles, int n, int k, int remainder)
{
	int	i;
	int	prev;

	doubles[0] = 0;
	doubles[1] = n / k + remainder;
	prev = doubles[1];
	i = 2;
	while (i < 2 * (k / 2))
	{
		doubles[i] = prev;
		doubles[i + 1] = prev + n / k;
		prev = doubles[i + 1];
		i += 2;
	}
	return ;
}

static void	populate_triples(int *triples, int n, int k, int remainder)
{
	int	i;
	int	prev;

	i = 0;
	prev = remainder + (k / 2) * (n / k);
	while (i < 3 * (k / 4))
	{
		triples[i] = prev;
		triples[i + 1] = prev + (n / k) / 2;
		triples[i + 2] = prev + (n / k);
		prev = triples[i + 2];
		i += 3;
	}
	return ;
}

static void	populate_quads(int *quads, int n, int k, int remainder)
{
	int	i;
	int	prev;

	i = 0;
	prev = remainder + ((k / 2) + (k / 4)) * (n / k);
	while (i < 4 * (k / 4))
	{
		quads[i] = prev;
		quads[i + 1] = prev + (n / k) / 3;
		quads[i + 2] = prev + 2 * ((n / k) / 3);
		quads[i + 3] = prev + (n / k);
		prev = quads[i + 3];
		i += 4;
	}
	return ;
}

static void	fill_buckets(int **buckets, int *doubles, int *triples, int *quads)
{
	buckets[0] = doubles;
	buckets[1] = triples;
	buckets[2] = quads;
	return ;
}

int	**get_quad_buckets(t_config *config, int k)
{
	int	**buckets;
	int	*doubles;
	int	*triples;
	int	*quads;
	int	remainder;

	buckets = malloc(3 * sizeof(int *));
	if (!buckets)
		return (NULL);
	doubles = malloc(2 * (k / 2) * sizeof(int));
	if (!doubles)
		return (free(buckets), NULL);
	triples = malloc(3 * (k / 4) * sizeof(int));
	if (!triples)
		return (free(buckets), free(doubles), NULL);
	quads = malloc(4 * (k / 4) * sizeof(int));
	if (!quads)
		return (free(buckets), free(doubles), free(triples), NULL);
	remainder = config->size % 4 + config->size % k;
	populate_doubles(doubles, config->size - (config->size % 4), k, remainder);
	populate_triples(triples, config->size - (config->size % 4), k, remainder);
	populate_quads(quads, config->size - (config->size % 4), k, remainder);
	fill_buckets(buckets, doubles, triples, quads);
	return (buckets);
}
