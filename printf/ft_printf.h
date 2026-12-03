/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:40:52 by ltalpain          #+#    #+#             */
/*   Updated: 2026/12/03 14:29:24 by ltalpain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
#define FT_PRINTF_H

#include <unistd.h>
#include <stdarg.h>

# define HEXA_CHAR "0123456789abcdef"

int		ft_printf(const char *format, ...);

int		ft_argcounter(const char *format);
char	*ft_findtype(const char *format, int index, int nbarg, int *pcnt);
void	ft_printend(const char *text, int nbarg, int *cnt);

void	ft_writechar(char c, int *cnt);
void	ft_writeconststring(const char *s, int *cnt);
void	ft_writestring(char *s, int *cnt);

void	ft_intrecursive(long int n, int *cnt);
void	ft_writeint(int n, int *cnt);
void	ft_uintrecursive(unsigned int n, int *cnt);
void	ft_writeuint(unsigned int n, int *cnt);

void	ft_converter(unsigned int n, int maj, int *cnt);
void	ft_writehexa(unsigned int n, int maj, int *cnt);
void	ft_converterlong(unsigned long n, int maj, int *cnt);
void	ft_writehexalong(unsigned long n, int maj, int *cnt);

void	ft_pointeradress(void *p, int *cnt);

#endif