/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 15:24:18 by clferrei          #+#    #+#             */
/*   Updated: 2026/05/06 10:32:06 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_hex(unsigned long n, char *hexa)
{
	int		len;

	len = 0;
	if (n >= 16)
		len = len + ft_print_hex(n / 16, hexa);
	len = len + write (1, &hexa[n % 16], 1);
	return (len);
}
