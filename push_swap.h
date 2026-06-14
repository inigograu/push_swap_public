/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 12:39:20 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/11 16:08:05 by igrau-y-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// TO DO: clean up this header file

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include "libft/libft.h"

typedef enum e_strategy
{
	run_simple,
	run_medium,
	run_complex,
	run_adaptive
}	t_strategy;

typedef struct s_config
{
	int			bench;
	t_strategy	strategy;
	int			has_strat;
	int			*input;
	int			size;
	int			sa;
	int			sb;
	int			ss;
	int			pa;
	int			pb;
	int			ra;
	int			rb;
	int			rr;
	int			rra;
	int			rrb;
	int			rrr;
	int			total_ops;
}	t_config;

/* input */
t_config	*initialization_config(void);
int			parse_flags(t_config *config, int argc, char **argv, int *i);
char		**detect_input(int argc, char **argv, int *i);
int			validation(char **raw_input);
int			*conversion_int(char **raw_input, t_config *config);
int			doubles_check(int *numbers_input, t_config *config);
int			*copy_sort(int *numbers_input, int size);
t_list		*create_list(int *numbers_input, int *copy, int size);
/* movements */
void		pb(t_list **a, t_list **b, t_config *config);
void		pa(t_list **b, t_list **a, t_config *config);
void		sa(t_list **a, t_config *config);
void		sb(t_list **b, t_config *config);
void		ss(t_list **a, t_list **b, t_config *config);
void		ra(t_list **a, t_config *config);
void		rra(t_list **a, t_config *config);
void		rb(t_list **b, t_config *config);
void		rrb(t_list **b, t_config *config);
void		rr(t_list **a, t_list **b, t_config *config);
void		rrr(t_list **a, t_list **b, t_config *config);
/* specials */
double		compute_disorder(int *number_input, int size);
int			get_bucket_count(t_config *config);
int			**get_quad_buckets(t_config *config, int k);
void		get_bounds(t_config *config, int *k_v, int bucket, int bounds[3]);
int			insert_element(t_list **a, t_list **b, t_config *config);
int			insert_or_find(t_list **a, t_list **b, t_config *config, int *bucket);
void		push_back(t_list **a, t_list **b, t_config *config);
void		sort_irregular_bucket(t_list **a, t_list **b, t_config *config);
void		insertion_sort(t_list **b, t_config *config, int bound);
int			is_sorted(t_list **a);
void		rotate_smart(t_list **a, t_config *config, int min, int max);
int			get_dist_top(t_list **a, int min, int max);
int			get_dist_bot(t_list **a, int min, int max);
/* sortings */
void		sort_three(t_list **a, t_config *config);
void		sort_four(t_list **a, t_config *config);
void		sort_five(t_list **a, t_config *config);
void		simple_sort(t_list **a, t_config *config);
void		medium_sort(t_list **a, t_config *config);
int		bucket_sort(t_list **a, t_config *config);
void		quad_sort(t_list **a, t_list **b, t_config *config, int **buckets);
void		radix_sort(t_list **a, t_config *config);
/* turk */
void		create_positions(t_list *stack);
void		update_positions(t_list *a, t_list *b);
t_list		*find_target(t_list **a, t_list **b);
void		check_prices(t_list **a, t_list **b);
t_list		*find_cheapest(t_list **stack);
void		double_rotation(t_list **a, t_list **b, t_config *config,
				t_list *cheapest);
t_list		*find_max_node(t_list *stack);
void		push_cheap(t_list **a, t_list **b, t_config *config,
				t_list *cheapest);
void		back_to_a(t_list **a, t_list **b, t_config *config);
void		rotate_sorted(t_list **a, t_config *config);
void		turk_sort(t_list **a, t_config *config);
/* stderr printing */
int			ft_printerr(const char *s, ...);
int			ft_printerr_int(int n);
int			ft_printerr_float(double n, int prec);
/* cleanup */
void		free_config(t_config **config);
void		free_raw_input(char ***raw_input, int failure_index);
void		free_stack(t_list **head);
/* testing (remove these) */
void		print_list(t_list **a);
#endif
