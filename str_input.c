/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_input.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/22 12:31:42 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/10 14:05:05 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_config	*initialization_config(void)
{
	t_config	*config;

	config = (t_config *)malloc(sizeof(t_config));
	if (!config)
		return (NULL);
	config->bench = 0;
	config->strategy = run_adaptive;
	config->has_strat = 0;
	config->input = NULL;
	config->size = 0;
	config->sa = 0;
	config->sb = 0;
	config->ss = 0;
	config->pa = 0;
	config->pb = 0;
	config->ra = 0;
	config->rb = 0;
	config->rr = 0;
	config->rra = 0;
	config->rrb = 0;
	config->rrr = 0;
	config->total_ops = 0;
	return (config);
}

static int	bench_check(t_config *config, int argc, char **argv, int *i)
{
	if (*i < argc && ft_strcmp(argv[*i], "--bench") == 0)
	{
		config->bench = 1;
		(*i)++;
	}
	return (1);
}

static int	strategy_check(t_config *config, int argc, char **argv, int *i)
{
	while (*i < argc && ft_strncmp(argv[*i], "--", 2) == 0)
	{
		if (config->has_strat == 1)
			return (0);
		if (ft_strcmp(argv[*i], "--simple") == 0)
			config->strategy = run_simple;
		else if (ft_strcmp(argv[*i], "--medium") == 0)
			config->strategy = run_medium;
		else if (ft_strcmp(argv[*i], "--complex") == 0)
			config->strategy = run_complex;
		else if (ft_strcmp(argv[*i], "--adaptive") == 0)
			config->strategy = run_adaptive;
		else
			return (0);
		config->has_strat = 1;
		(*i)++;
	}
	return (1);
}

int	parse_flags(t_config *config, int argc, char **argv, int *i)
{
	bench_check(config, argc, argv, i);
	if (!strategy_check(config, argc, argv, i))
		return (0);
	return (1);
}

char	**detect_input(int argc, char **argv, int *i)
{
	char	**raw_input;
	int		j;

	if (argc - *i == 1)
	{
		return (ft_split(argv[*i], ' '));
	}
	raw_input = (char **)malloc(sizeof(char *) * (argc - *i + 1));
	if (!raw_input)
		return (NULL);
	j = 0;
	while (*i < argc)
	{
		raw_input[j] = ft_strdup(argv[*i]);
		if (!raw_input[j])
			return (free_raw_input(&raw_input, j), NULL);
		(*i)++;
		j++;
	}
	raw_input[j] = NULL;
	return (raw_input);
}
