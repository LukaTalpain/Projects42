/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltalpain <ltalpain@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:50:47 by ltalpain          #+#    #+#             */
/*   Updated: 2026/12/02 15:04:00 by ltalpain         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void    ft_pointeradress(void *p, int *cnt)
{
    unsigned long   ptr;

    ptr = (unsigned long) p;
    if (p == NULL)
    {
        ft_writestring("(nil)", cnt);
    }
    else
    {
        ft_writestring("0x", cnt);
        ft_writehexalong(ptr, 0, cnt);
    }
}