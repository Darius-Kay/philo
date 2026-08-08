/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dakaymak <dakaymak@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 19:33:20 by dakaymak          #+#    #+#             */
/*   Updated: 2026/08/08 18:44:01 by dakaymak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <string.h>

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*buf;
	size_t	len;

	if (nmemb == 0 || size == 0)
	{
		buf = malloc(0);
		if (!buf)
			return (NULL);
		return (buf);
	}
	if (size != 0 && (nmemb > ((size_t) - 1) / size))
		return (NULL);
	len = nmemb * size;
	buf = malloc(len);
	if (!buf)
		return (NULL);
	memset(buf, 0, len);
	return (buf);
}

int	ft_atoi(const char *nptr)
{
	int	res;
	int	sign;
	int	i;

	i = 0;
	res = 0;
	sign = 1;
	while ((nptr[i] >= '\t' && nptr[i] <= '\r') || (nptr[i] == ' '))
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = sign * (-1);
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		res = res * 10 + nptr[i] - '0';
		i++;
	}
	res = res * sign;
	return (res);
}

int	ft_strisnum(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

void	free_with_protection(void *ptr)
{
	if (ptr)
		free(ptr);
}
