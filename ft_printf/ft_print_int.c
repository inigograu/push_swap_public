/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_int.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 15:22:59 by clferrei          #+#    #+#             */
/*   Updated: 2026/05/06 11:26:19 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_int(int n)
{
	int		len;
	char	c;
	long	num;

	len = 0;
	num = n;
	if (num < 0)
	{
		write (1, "-", 1);
		len++;
		num = -num;
	}
	if (num >= 10)
		len = len + ft_print_int(num / 10);
	c = num % 10 + '0';
	write (1, &c, 1);
	len++;
	return (len);
}
