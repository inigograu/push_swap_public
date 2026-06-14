/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printerr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 12:42:43 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/05 17:59:33 by igrau-y-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include "push_swap.h"

static int	print_format(char c, va_list args, int prec)
{
	if (c == 'i')
		return (ft_printerr_int(va_arg(args, int)));
	if (c == 'f')
		return (ft_printerr_float(va_arg(args, double), prec));
	if (c == '%')
		return (write(2, "%", 1));
	return (0);
}

static int	get_prec(const char *s, int *i)
{
	int	prec;

	prec = 0;
	while (s[*i] >= '0' && s[*i] <= '9')
	{
		prec = (prec * 10) + (s[*i] - '0');
		(*i)++;
	}
	return (prec);
}

static int	is_type(char c)
{
	char	*types;

	types = "if%";
	while (*types)
		if (c == *types++)
			return (1);
	return (0);
}

static int	handle_format(const char *s, int *i, va_list args)
{
	int	len;
	int	prec;

	len = 0;
	prec = 6;
	if (s[*i] == '%')
	{
		if (s[*i + 1] == '\0')
			return (0);
		(*i)++;
		if (s[*i] == '.')
		{
			(*i)++;
			prec = get_prec(s, i);
		}
		if (is_type(s[*i]))
			len = len + print_format(s[*i], args, prec);
		else
		{
			len = len + write (2, "%", 1);
			len = len + write (2, &s[*i], 1);
		}
	}
	return (len);
}

int	ft_printerr(const char *s, ...)
{
	int				i;
	int				len;
	va_list			args;

	i = 0;
	len = 0;
	if (!s)
		return (0);
	va_start(args, s);
	while (s[i] != '\0')
	{
		if (s[i] == '%')
			len = len + handle_format(s, &i, args);
		else
			len = len + write(2, &s[i], 1);
		i++;
	}
	va_end(args);
	return (len);
}
