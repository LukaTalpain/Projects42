/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_nbr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:49:34 by ltalpain          #+#    #+#             */
/*   Updated: 2026/12/02 15:03:55 by ltalpain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void ft_intrecursive(long int n, int *cnt)
{
    if (n >= 1)
    {
        ft_intrecursive(n / 10, cnt);
        n = (n % 10) + '0';
        ft_writechar(n, cnt);
    }
}

void ft_writeint(int n, int *cnt)
{
    long int nbr;

    nbr = (long int)n;
    if (nbr < 0)
    {
        ft_writechar('-', cnt);
        nbr = nbr * (-1);
    }
    if (nbr == 0)
        ft_writechar('0', cnt);
    ft_intrecursive(nbr, cnt);
}

void ft_uintrecursive(unsigned int n, int *cnt)
{
    if (n >= 1)
    {
        ft_uintrecursive(n / 10, cnt);
        n = (n % 10) + '0';
        ft_writechar(n, cnt);
    }
}

void ft_writeuint(unsigned int n, int *cnt)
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