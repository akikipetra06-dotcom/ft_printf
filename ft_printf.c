/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:03:29 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/19 10:34:18 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_convert(char format, va_list *args)
{
	if (format == 'c')
		return (ft_putchar_int((char)va_arg(*args, int)));
	if (format == 's')
		return (ft_putstr_int(va_arg(*args, const char *)));
	if (format == 'p')
		return (ft_putptr(va_arg(*args, void *)));
	if (format == 'd' || format == 'i')
		return (ft_putnbr_fd_count(va_arg(*args, int)));
	if (format == 'u')
		return (ft_putbase_count(va_arg(*args, unsigned int), "0123456789"));
	if (format == 'x')
		return (ft_putbase_count(va_arg(*args, unsigned int),
				"0123456789abcdef"));
	if (format == 'X')
		return (ft_putbase_count(va_arg(*args, unsigned int),
				"0123456789ABCDEF"));
	if (format == '%')
		return (ft_putchar_int('%'));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		total;

	if (!format)
		return (-1);
	total = 0;
	va_start(args, format);
	while (*format)
	{
		if (*format != '%')
			total += ft_putchar_int(*format);
		else if (*format == '%' && *(format + 1))
		{
			format++;
			total += ft_convert(*format, &args);
		}
		format++;
	}
	va_end(args);
	return (total);
}
