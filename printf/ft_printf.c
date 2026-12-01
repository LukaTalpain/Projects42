/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 17:14:47 by ltalpain          #+#    #+#             */
/*   Updated: 2026/12/01 12:13:04 by ltalpain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdarg.h>
#include <stdio.h>


void    ft_writechar(char   c, int  *cnt)
{
    (*cnt)++;
    write (1, &c, 1);
}

void    ft_intrecursive(long int n, int *cnt)
{
    if (n >= 1)
    {
        ft_intrecursive(n / 10, cnt);
        n = (n % 10) + '0';
        ft_writechar(n, cnt);
    }
}

void    ft_writeconststring(const char   *s, int    *cnt)
{
    int i;
    char    *str;

    i = 0;
    str = (char *)s;
    while (str[i])
    {
        ft_writechar(str[i], cnt);
        i++;
    }
}

void    ft_writestring(char   *s, int *cnt)
{
    int i;
    char    *str;

    i = 0;
    str = (char *)s;
    while (str[i])
    {
        ft_writechar(str[i], cnt);
        i++;
    }
}

void    ft_writeint(int n, int  *cnt)
{
    long int    nbr;

    nbr = (long int) n;
    if (nbr < 0)
    {
        ft_writechar('-', cnt);
        nbr = nbr * (-1);
    }
    if (nbr == 0)
        ft_writechar('0', cnt);
    ft_intrecursive(nbr, cnt);
}


void    ft_uintrecursive(unsigned int n, int *cnt)
{
    if (n >= 1)
    {
        ft_uintrecursive(n / 10, cnt);
        n = (n % 10) + '0';
        ft_writechar(n, cnt);
    }
}


void    ft_writeuint(unsigned int   n, int *cnt)
{
    if (n == 0)
    {
        ft_writechar('0', cnt);
    }
    else
    {
        ft_uintrecursive(n, cnt);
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
char    ft_findtype(const char *format, int index, int nbarg, int *pcnt)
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
                if (format[i] == '\0')
                    return (-1);
                return (format[i]);
            }
            i++;
        }
        if (cnt == index)
            ft_writechar(format[i], pcnt);
        i++;
    }
    return (-1);
}

void    ft_printend(const char *text, int nbarg, int *cnt)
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
            ft_writechar(text[i], cnt);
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
    int cnt;

    i = 0;
    cnt = 0;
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
                ft_writestring(va_arg(ap, char *), &cnt);
            else if (ftype == '%')
                ft_writechar('%', &cnt);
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


int main(void)
{
    printf ("je suis%%%%%%%%s %d c%dook ", 42, 54);
    // int i = ft_printf("je sui%%%%%%%%s %u c%cook%% ", -1, 'o');
    // ft_printf("\n%d", i);
    return 0;
}
