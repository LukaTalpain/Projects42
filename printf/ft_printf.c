/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 17:14:47 by ltalpain          #+#    #+#             */
/*   Updated: 2026/11/30 17:43:22 by ltalpain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdarg.h>
#include <stdio.h>

void    ft_intrecursive(long int n)
{
    if (n >= 1)
    {
        ft_intrecursive(n / 10);
        n = (n % 10) + '0';
        write (1, &n, 1);
    }
}

void    ft_writeconststring(const char   *s)
{
    int i;
    char    *str;

    i = 0;
    str = (char *)s;
    while (str[i])
    {
        write (1, &str[i], 1);
        i++;
    }
}

void    ft_writestring(char   *s)
{
    int i;
    char    *str;

    i = 0;
    str = (char *)s;
    while (str[i])
    {
        write (1, &str[i], 1);
        i++;
    }
}

void    ft_putchar(char   c)
{
    write (1, &c, 1);
}

void    ft_writeint(int n)
{
    long int    nbr;

    nbr = (long int) n;
    if (nbr < 0)
    {
        write(1, "-", 1);
        nbr = nbr * (-1);
    }
    if (nbr == 0)
        write(1, "0", 1);
    ft_intrecursive(nbr);
}


void    ft_uintrecursive(unsigned int n)
{
    if (n >= 1)
    {
        ft_uintrecursive(n / 10);
        n = (n % 10) + '0';
        write (1, &n, 1);
    }
}


void    ft_writeuint(unsigned int   n)
{
    if (n == 0)
    {
        write (1, "0", 1);
    }
    else
    {
        ft_uintrecursive(n);
    }
}


int ft_argcounter(const char *format)
{
    int cnt;
    int i;

    cnt = 0;
    i = 0;
    while (format[i])
    {
        if (format[i] == '%')
            cnt++;
        i++;
    }
    return (cnt);
}
char    ft_findtype(const char *format, int index, int nbarg)
{
    int cnt;
    int i;

    i = 0;
    cnt = 0;
    if (index > nbarg)
        return (-1);
    while (format[i])
    {
        if (format[i] == '%')
        {
            cnt++;
            i++;
            while (format[i] && format[i] == ' ')
                    i++;
            if (index == cnt - 1)
            {
                return (format[i]);
            }
            i++;
        }
        if (cnt == index)
            ft_putchar(format[i]);
        i++;
    }
}

void    ft_printend(const char *text, int nbarg)
{
    int i;

    i = 0;
    while (text[i])
    {
        if (text[i] == '%')
        {
            nbarg--;
            i++;
            while (text[i] && text[i] == ' ')
                    i++;
            i++;
        }
        if (nbarg == 0)
        {
            ft_putchar(text[i]);
        }
        i++;
    }
}

int ft_printf(const char *format, ...)
{
    va_list ap;
    int nbarg;
    char    ftype;
    int i;

    i = 0;
    nbarg = ft_argcounter(format);
    if (nbarg == 0)
        ft_writeconststring(format);
    else
    {
        va_start(ap, format);
        while (i < nbarg)
        {
            ftype = ft_findtype(format, i, nbarg);
            // ft_putchar(ftype);
            if (ftype == 'i' || ftype == 'd')
                ft_writeint(va_arg(ap, int));


            if (i == nbarg - 1)
            {
                ft_printend(format, nbarg);
            }
            i++;
        }
        va_end(ap);
    }
    return (2);
}


int main(void)
{
    printf ("vrai fonction :\n je suis %        i c%dook ", 42);
    ft_printf("ma fonction :\n je suis %        i c%dook ", 42);
    return 0;
}
