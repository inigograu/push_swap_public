/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 11:18:35 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/05 18:19:10 by igrau-y-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	validation(char **raw_input)
{
	int	j;
	int	i;

	i = 0;
	while (raw_input[i])
	{
		j = 0;
		if (raw_input[i][j] == '-' || raw_input[i][j] == '+')
			j++;
		if (raw_input[i][j] == '\0')
			return (1);
		while (raw_input[i][j])
		{
			if (!ft_isdigit(raw_input[i][j]))
			{
				while (raw_input[i])
					i++;
				free_raw_input(&raw_input, i);
				return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

int	*conversion_int(char **raw_input, t_config *config)
{
	int		size;
	long	value;
	int		i;
	int		*num_input;

	size = 0;
	while (raw_input[size])
		size++;
	config->size = size;
	num_input = malloc(sizeof(int) * size);
	if (!num_input)
		return (free_raw_input(&raw_input, size), NULL);
	i = 0;
	while (raw_input[i])
	{
		value = ft_atol(raw_input[i]);
		if (value > INT_MAX || value < INT_MIN)
			return (free_raw_input(&raw_input, size), free(num_input), NULL);
		num_input[i] = (int)value;
		i++;
	}
	free_raw_input(&raw_input, size);
	return (num_input);
}

int	doubles_check(int *numbers_input, t_config *config)
{
	int	i;
	int	j;
	int	size;

	i = 0;
	size = config->size;
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			if (numbers_input[i] == numbers_input[j])
				return (free(numbers_input), 1);
			j++;
		}
		i++;
	}
	return (0);
}

int	*copy_sort(int *numbers_input, int size)
{
	int	*copy;
	int	i;
	int	j;

	copy = malloc(sizeof(int) * size);
	if (!copy)
		return (free(numbers_input), NULL);
	i = -1;
	while (++i < size)
		copy[i] = numbers_input[i];
	i = 0;
	while (i < size)
	{
		j = i + 1;
		while (j < size)
		{
			if (copy[i] > copy[j])
				ft_swap(&copy[i], &copy[j]);
			j++;
		}
		i++;
	}
	return (copy);
}

t_list	*create_list(int *numbers_input, int *copy, int size)
{
	t_list	*a;
	t_list	*new;
	int		i;
	int		j;

	a = NULL;
	i = 0;
	while (i < size)
	{
		j = 0;
		while (copy[j] != numbers_input[i])
			j++;
		new = ft_lstnew(numbers_input[i], j);
		if (!new)
			return (free(numbers_input), free(copy), free_stack(&a), NULL);
		ft_lstadd_back(&a, new);
		i++;
	}
	free(copy);
	return (a);
}
