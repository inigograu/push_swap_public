/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 09:11:53 by clferrei          #+#    #+#             */
/*   Updated: 2026/05/06 09:54:12 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_ptr(void *p)
{
	int				len;

	len = 0;
	if (p == NULL)
	{
		len = len + write (1, "(nil)", 5);
		return (len);
	}
	len = len + write (1, "0x", 2);
	len = len + ft_print_hex((unsigned long)p, "0123456789abcdef");
	return (len);
}
