/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_float.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/28 17:23:07 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/04 12:47:16 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdio.h>

static int	ft_putnbr(long n)
{
	int	len;

	len = 0;
	if (n >= 10)
		len = len + ft_putnbr(n / 10);
	len = len + write(1, &"0123456789"[n % 10], 1);
	return (len);
}

static long	ft_float_to_long(int prec)
{
	long	times;

	times = 1;
	while (prec)
	{
		times *= 10;
		prec--;
	}
	return (times);
}

static double	ft_is_negative(double n)
{
	if (n < 0)
		n -= n;
	return (n);
}

int	ft_print_float(double n, int prec)
{
	int		len;
	long	int_part;
	double	frac_part;
	int		i;

	len = 0;
	if (n < 0)
		len += write(1, "-", 1);
	n = ft_is_negative(n);
	int_part = (long)n;
	frac_part = (n - int_part);
	len = len + ft_putnbr(int_part);
	len = len + write(1, ".", 1);
	frac_part = frac_part * ft_float_to_long(prec);
	i = 1;
	while (i < prec)
	{
		if ((long)frac_part < ft_float_to_long(i))
			len = len + write(1, "0", 1);
		i++;
	}
	len = len + ft_putnbr((long)frac_part);
	return (len);
}
