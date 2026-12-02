/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:45:27 by ltalpain          #+#    #+#             */
/*   Updated: 2026/12/02 15:04:06 by ltalpain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void    ft_converterlong(unsigned long n, int maj, int *cnt)
{
    char    temp;

    temp = HEXA_CHAR[n];
    if (temp >= 'a' && temp <= 'z')
    {
        if (maj == 1)
            ft_writechar(temp - 32, cnt);
        else 
            ft_writechar(temp, cnt);
    }
    else
    {
        ft_writechar(temp, cnt);
    }
}

void    ft_writehexalong(unsigned long n, int maj, int *cnt)
{
    if (n >= 16)
    {
        ft_writehexalong(n / 16, maj, cnt);
        ft_writehexalong(n % 16, maj, cnt);
    }
    else
    {
        ft_converterlong(n, maj, cnt);
    }
}

void    ft_converter(unsigned int n, int maj, int *cnt)
{
    char    temp;

    temp = HEXA_CHAR[n];
    if (temp >= 'a' && temp <= 'z')
    {
        if (maj == 1)
            ft_writechar(temp - 32, cnt);
        else 
            ft_writechar(temp, cnt);
    }
    else
    {
        ft_writechar(temp, cnt);
    }
}


void    ft_writehexa(unsigned int n, int maj, int *cnt)
{
    if (n >= 16)
    {
        ft_writehexa(n / 16, maj, cnt);
        ft_writehexa(n % 16, maj, cnt);
    }
    else
    {
        ft_converter(n, maj, cnt);
    }
}
