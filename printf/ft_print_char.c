/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_char.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:47:06 by ltalpain          #+#    #+#             */
/*   Updated: 2026/12/02 15:03:46 by ltalpain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void ft_writechar(char c, int *cnt)
{
    (*cnt)++;
    write(1, &c, 1);
}

void ft_writestring(char *s, int *cnt)
{
    int i;
    char *str;

    i = 0;
    if (!s)
    {
        ft_writestring("(null)", cnt);
        return;
    }
    str = (char *)s;
    while (str[i])
    {
        ft_writechar(str[i], cnt);
        i++;
    }
}

void ft_writeconststring(const char *s, int *cnt)
{
    int i;
    char *str;

    i = 0;
    str = (char *)s;
    while (str[i])
    {
        ft_writechar(str[i], cnt);
        i++;
    }
}