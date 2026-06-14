/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clferrei <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 12:42:43 by clferrei          #+#    #+#             */
/*   Updated: 2026/06/03 09:47:50 by clferrei         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_format(char c, va_list args, int prec)
{
	if (c == 'c')
		return (ft_print_char(va_arg(args, int)));
	if (c == 's')
		return (ft_print_str(va_arg(args, char *)));
	if (c == 'd' || c == 'i')
		return (ft_print_int(va_arg(args, int)));
	if (c == 'u')
		return (ft_print_unsigned(va_arg(args, unsigned int)));
	if (c == 'x')
		return (ft_print_hex(va_arg(args, unsigned int), "0123456789abcdef"));
	if (c == 'X')
		return (ft_print_hex(va_arg(args, unsigned int), "0123456789ABCDEF"));
	if (c == 'p')
		return (ft_print_ptr(va_arg(args, void *)));
	if (c == 'f')
		return (ft_print_float(va_arg(args, double), prec));
	if (c == '%')
		return (write(1, "%", 1));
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

int	is_type(char c)
{
	char	*types;

	types = "csiduxXpf%";
	while (*types)
		if (c == *types++)
			return (1);
	return (0);
}

int	handle_format(const char *s, int *i, va_list args)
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
			len = len + write (1, "%", 1);
			len = len + write (1, &s[*i], 1);
		}
	}
	return (len);
}

int	ft_printf(const char *s, ...)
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
			len = len + write(1, &s[i], 1);
		i++;
	}
	va_end(args);
	return (len);
}
/*
#include <stdio.h>
#include <limits.h>
#include "ft_printf.h"

int main(void)
{
    int len1, len2;
    int a = 42;
    void *ptr = &a;

    printf("\n===== BASIC MIX =====\n");
    len1 = printf("ORIG: %c | %s | %d | %i | %u | %x | %X | %p | %%\n",
        'A', "hello", -42, 42, 42u, 255, 255, ptr);
    len2 = ft_printf("MINE: %c | %s | %d | %i | %u | %x | %X | %p | %%\n",
        'A', "hello", -42, 42, 42u, 255, 255, ptr);
    printf("len1=%d len2=%d\n\n", len1, len2);

    printf("\n===== NULL STRESS =====\n");
    char *s = NULL;

    len1 = printf("ORIG: %s | %p\n", s, NULL);
    len2 = ft_printf("MINE: %s | %p\n", s, NULL);
    printf("len1=%d len2=%d\n\n", len1, len2);

    printf("\n===== INT EDGE CASES =====\n");
    len1 = printf("ORIG: %d %d %d %i\n", INT_MIN, INT_MAX, 0, -1);
    len2 = ft_printf("MINE: %d %d %d %i\n", INT_MIN, INT_MAX, 0, -1);
    printf("len1=%d len2=%d\n\n", len1, len2);

    printf("\n===== UNSIGNED EDGE CASES =====\n");
    len1 = printf("ORIG: %u %u %u\n", 0u, UINT_MAX, 123456789u);
    len2 = ft_printf("MINE: %u %u %u\n", 0u, UINT_MAX, 123456789u);
    printf("len1=%d len2=%d\n\n", len1, len2);

    printf("\n===== HEX EDGE CASES =====\n");
    len1 = printf("ORIG: %x %x %X %X\n", 0, 255, 255, UINT_MAX);
    len2 = ft_printf("MINE: %x %x %X %X\n", 0, 255, 255, UINT_MAX);
    printf("len1=%d len2=%d\n\n", len1, len2);

    printf("\n===== POINTER EDGE CASES =====\n");
    len1 = printf("ORIG: %p %p %p\n", ptr, NULL, (void *)0);
    len2 = ft_printf("MINE: %p %p %p\n", ptr, NULL, (void *)0);
    printf("len1=%d len2=%d\n\n", len1, len2);

    printf("\n===== STRESS MIX =====\n");
    len1 = printf("ORIG: %c %s %d %u %x %X %p %% END\n",
        'Z', "stress_test", INT_MIN, 4294967295u,
        3735928559u, 3735928559u, ptr);
    len2 = ft_printf("MINE: %c %s %d %u %x %X %p %% END\n",
        'Z', "stress_test", INT_MIN, 4294967295u,
        3735928559u, 3735928559u, ptr);
    printf("len1=%d len2=%d\n\n", len1, len2);

    printf("\n===== EDGE FORMAT BREAKERS =====\n");
    len2 = ft_printf("MINE: %\n");
    printf("len2=%d\n", len2);

    len2 = ft_printf("MINE: %q %r %z %%\n");
    printf("len2=%d\n", len2);

	ft_printf("Hello %a World");

    printf("\n===== DONE =====\n");
    return (0);
}*/
