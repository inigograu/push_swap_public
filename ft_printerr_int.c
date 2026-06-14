/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printerr_int.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/05 15:22:59 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/05 18:00:47 by igrau-y-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	ft_printerr_int(int n)
{
	int		len;
	char	c;
	long	num;

	len = 0;
	num = n;
	if (num < 0)
	{
		write (2, "-", 1);
		len++;
		num = -num;
	}
	if (num >= 10)
		len = len + ft_printerr_int(num / 10);
	c = num % 10 + '0';
	write (2, &c, 1);
	len++;
	return (len);
}
