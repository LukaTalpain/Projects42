/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 17:14:47 by ltalpain          #+#    #+#             */
/*   Updated: 2026/12/03 14:58:26 by ltalpain         ###   ########.fr       */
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
    char *ptype;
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
            ptype = ft_findtype(format, i, nbarg, &cnt);
            // ft_writechar(ptype);
            if (ptype[0] == 'i' || ptype[0] == 'd')
                ft_writeint(va_arg(ap, int), &cnt);
            else if (ptype[0] == 'u')
                ft_writeuint(va_arg(ap, unsigned int), &cnt);
            else if (ptype[0] == 'c')
                ft_writechar(va_arg(ap, int), &cnt);
            else if (ptype[0] == 's')
            {
                ft_writestring(va_arg(ap, char *), &cnt);
            }
            else if (ptype[0] == '%')
                ft_writechar('%', &cnt);
            else if (ptype[0] == 'x')
                ft_writehexa(va_arg(ap, unsigned int), 0, &cnt);
            else if (ptype[0] == 'X')
                ft_writehexa(va_arg(ap, unsigned int), 1, &cnt);
            else if (ptype[0] == 'p')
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
