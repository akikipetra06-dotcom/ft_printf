/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pakiki <pakiki@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 10:03:54 by pakiki            #+#    #+#             */
/*   Updated: 2026/11/19 18:00:32 by pakiki           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include "libft/libft.h"
# include <stdarg.h>
# include <stdint.h>

int	ft_printf(const char *format, ...);
int	ft_putbase_count(unsigned long long n,
		const char *base);
int	ft_putchar_int(char c);
int	ft_putstr_int(const char *s);
int	ft_putptr(void *ptr);
int	ft_putnbr_fd_count(int n);

#endif
