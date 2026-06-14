/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: igrau-y- <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/05 15:18:05 by igrau-y-          #+#    #+#             */
/*   Updated: 2026/06/10 12:30:17 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_config(t_config **config)
{
	if (!config || !(*config))
		return ;
	if ((*config)->input)
	{
		free((*config)->input);
		(*config)->input = NULL;
	}
	free(*config);
	*config = NULL;
	return ;
}

void	free_raw_input(char ***raw_input, int failure_index)
{
	int	i;

	if (!raw_input || !(*raw_input))
		return ;
	i = 0;
	while (i < failure_index && (*raw_input)[i])
	{
		free((*raw_input)[i]);
		(*raw_input)[i] = NULL;
		i++;
	}
	free(*raw_input);
	*raw_input = NULL;
	return ;
}

void	free_stack(t_list **head)
{
	t_list	*trav;

	if (!head || !(*head))
		return ;
	while (*head)
	{
		trav = (*head)->next;
		free(*head);
		*head = trav;
	}
	free(*head);
	*head = NULL;
}
