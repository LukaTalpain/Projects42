/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_parse.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:43:14 by ltalpain          #+#    #+#             */
/*   Updated: 2026/12/03 14:58:05 by ltalpain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

char *ft_findtype(const char *format, int index, int nbarg, int *pcnt)
{
    int cnt;
    int i;
    char    *ptr;

    i = 0;
    cnt = 0;
    ptr = (char *) format;
    if (index > nbarg)
        return (NULL);
    while (ptr[i])
    {
        if (ptr[i] == '%')
        {
            cnt++;
            i++;
            if (index == cnt - 1)
            {
                if (ptr[i] == '\0')
                    return (NULL);
                return (ptr + i);
            }
            i++;
        }
        else if (cnt == index)
        {
            ft_writechar(ptr[i], pcnt);
            i++;
        }
        else
            i++;
    }
    return (NULL);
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
        {
            cnt++;
            i++;
        }
        if (format[i])
            i++;
    }
    return (cnt);
}

void ft_printend(const char *text, int nbarg, int *cnt)
{
    int i;

    i = 0;
    while (text[i])
    {
        if (text[i] == '%')
        {
            nbarg--;
            i++;
            if (text[i])
                i++;
        }
        else if (nbarg == 0 && text[i])
        {
            ft_writechar(text[i], cnt);
            i++;
        }
        else if (text[i])
            i++;
    }
}
