/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   one_philo.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dakaymak <dakaymak@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 22:20:51 by dakaymak          #+#    #+#             */
/*   Updated: 2026/08/08 22:45:03 by dakaymak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>
#include <unistd.h>

void	*one_philo(void	*arg)
{
	t_philo		*philo;
	t_shared	*data;

	philo = (t_philo *)arg;
	data = philo->data;
	printf("0 1 has taken a fork\n");
	usleep(50000);
	printf("%d 1 died\n", philo->data->input->time_td);
	return (NULL);
}
