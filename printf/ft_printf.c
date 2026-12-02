/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 17:14:47 by ltalpain          #+#    #+#             */
/*   Updated: 2026/12/02 15:18:39 by ltalpain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int ft_verifformat(const char *format)
{
    int i;
    int cnt;

    i = 0;
    cnt = 0;
    while (format[i])
    {
        i++;
    }
    i--;
    if (format[i] == '%')
    {
        while (format[i] == '%')
        {
            i--;
            cnt++;
        }
        if (cnt % 2 != 0)
            return (-1);
    }
    return (0);
}

int ft_printf(const char *format, ...)
{
    va_list ap;
    int nbarg;
    char ftype;
    int i;
    int cnt;

    i = 0;
    cnt = 0;
    if (!format)
        return (-1);
    if (ft_verifformat(format) == -1)
        return (-1);
    nbarg = ft_argcounter(format);
    if (nbarg == 0)
        ft_writeconststring(format, &cnt);
    else
    {
        va_start(ap, format);
        while (i < nbarg)
        {
            ftype = ft_findtype(format, i, nbarg, &cnt);
            // ft_writechar(ftype);
            if (ftype == 'i' || ftype == 'd')
                ft_writeint(va_arg(ap, int), &cnt);
            else if (ftype == 'u')
                ft_writeuint(va_arg(ap, unsigned int), &cnt);
            else if (ftype == 'c')
                ft_writechar(va_arg(ap, int), &cnt);
            else if (ftype == 's')
            {
                ft_writestring(va_arg(ap, char *), &cnt);
            }
            else if (ftype == '%')
                ft_writechar('%', &cnt);
            else if (ftype == 'x')
                ft_writehexa(va_arg(ap, unsigned int), 0, &cnt);
            else if (ftype == 'X')
                ft_writehexa(va_arg(ap, unsigned int), 1, &cnt);
            else if (ftype == 'p')
                ft_pointeradress(va_arg(ap, void *), &cnt);
            if (i == nbarg - 1)
            {
                ft_printend(format, nbarg, &cnt);
            }
            i++;
        }
        va_end(ap);
    }
    return (cnt);
}

