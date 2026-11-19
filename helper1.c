/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:03:16 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/19 10:34:26 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putbase_count(unsigned long long n, const char *base)
{
	unsigned long long	base_len;
	int					count;

	base_len = (unsigned long long)ft_strlen(base);
	count = 0;
	if (n >= base_len)
		count += ft_putbase_count(n / base_len, base);
	ft_putchar_fd(base[n % base_len], 1);
	return (count + 1);
}

int	ft_putchar_int(char c)
{
	ft_putchar_fd(c, 1);
	return (1);
}

int	ft_putstr_int(const char *s)
{
	if (!s)
		s = "(null)";
	ft_putstr_fd((char *)s, 1);
	return ((int)ft_strlen(s));
}

int	ft_putptr(void *ptr)
{
	int	count;

	if (!ptr)
		return (ft_putstr_int("(nil)"));
	count = ft_putstr_int("0x");
	count += ft_putbase_count((unsigned long long)(uintptr_t)ptr,
			"0123456789abcdef");
	return (count);
}

int	ft_putnbr_fd_count(int n)
{
	long	num;
	int		count;

	num = (long)n;
	count = 1;
	ft_putnbr_fd(n, 1);
	if (num < 0)
	{
		count++;
		num = -num;
	}
	while (num >= 10)
	{
		num /= 10;
		count++;
	}
	return (count);
}
