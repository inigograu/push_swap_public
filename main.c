/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 16:02:46 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/11 14:30:54 by igrau-y-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_list	*get_input(int argc, char **argv, t_config *config, int *i)
{
	char	**raw_input;
	int		*int_input;
	int		*copy;
	t_list	*stack_a;

	if (!parse_flags(config, argc, argv, i))
		return (free_config(&config), write(2, "Error\n", 6), NULL);
	raw_input = detect_input(argc, argv, i);
	if (!raw_input || validation(raw_input))
		return (free_config(&config), write(2, "Error\n", 6), NULL);
	int_input = conversion_int(raw_input, config);
	if (!int_input)
		return (free_config(&config), write(2, "Error\n", 6), NULL);
	config->input = int_input;
	if (doubles_check(config->input, config))
		return (free_config(&config), write(2, "Error\n", 6), NULL);
	copy = copy_sort(int_input, config->size);
	if (!copy)
		return (free_config(&config), write(2, "Error\n", 6), NULL);
	stack_a = create_list(int_input, copy, config->size);
	if (!stack_a)
		return (free_config(&config), write(2, "Error\n", 6), NULL);
	config->input = int_input;
	return (stack_a);
}

static void	hardcode_router(t_list **a, t_config *config)
{
	if (config->size == 2)
	{
		if ((*a)->content > (*a)->next->content)
			sa(a, config);
	}
	else if (config->size == 3)
		sort_three(a, config);
	else if (config->size == 4)
		sort_four(a, config);
	else if (config->size == 5)
		sort_five(a, config);
	return ;
}

static int	strategy_router(t_list **a, t_config *config, double disorder)
{
	if (config->strategy == run_adaptive
		&& (config->size == 1 || is_sorted(a)))
		return (1);
	if (config->strategy == run_adaptive
		&& config->size >= 2 && config->size <= 5)
		return (hardcode_router(a, config), 1);
	if (config->strategy == run_simple
		|| (config->strategy == run_adaptive && disorder < 0.2))
		return (simple_sort(a, config), 1);
	else if (config->strategy == run_medium
		|| (config->strategy == run_adaptive
			&& (disorder >= 0.2 && disorder < 0.5)))
		return (bucket_sort(a, config));
	else if (config->strategy == run_complex
		|| (config->strategy == run_adaptive && disorder >= 0.5))
		return (turk_sort(a, config), 1);
	return (0);
}

static void	print_benchmarks(t_config *c, double disorder)
{
	ft_printerr("[bench] disorder:  %.2f%\n", disorder);
	if (c->strategy == run_simple)
		ft_printerr("[bench] strategy:  Simple / O(n^2)\n");
	if (c->strategy == run_medium)
		ft_printerr("[bench] strategy:  Medium / O(n\u221an)\n");
	if (c->strategy == run_complex)
		ft_printerr("[bench] strategy:  Complex / O(n(log(n))\n");
	else if (c->strategy == run_adaptive)
	{
		ft_printerr("[bench] strategy:  Adaptive / ");
		if (disorder < 0.2)
			ft_printerr("O(n^2)\n");
		if (disorder >= 0.2 && disorder < 0.5)
			ft_printerr("O(n\u221an)\n");
		if (disorder >= 0.5)
			ft_printerr("O(n(log(n))\n");
	}
	ft_printerr("[bench] total_ops:  %i\n", c->total_ops);
	ft_printerr("[bench] sa:  %i  sb:  %i  ", c->sa, c->sb);
	ft_printerr("ss:  %i  pa:  %i  pb:  %i  \n", c->ss, c->pa, c->pb);
	ft_printerr("[bench] ra:  %i  rb:  %i  rr:  %i  ", c->ra, c->rb, c->rr);
	ft_printerr("rra:  %i  rrb:  %i  rrr:  %i\n", c->rra, c->rrb, c->rrr);
	return ;
}

int	main(int argc, char **argv)
{
	t_config	*config;
	t_list		*stack_a;
	int			i;
	double		disorder;

	if (argc == 1)
		return (1);
	config = initialization_config();
	if (!config)
		return (1);
	i = 1;
	stack_a = get_input(argc, argv, config, &i);
	if (!stack_a)
		return (1);
	disorder = compute_disorder(config->input, config->size);
	if (!strategy_router(&stack_a, config, disorder))
	{
		write(2, "Error\n", 6);
		return (free_stack(&stack_a), free_config(&config), 1);
	}
	if (config->bench)
		print_benchmarks(config, disorder);
	free_stack(&stack_a);
	free_config(&config);
	return (0);
}
