/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dakaymak <dakaymak@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 21:45:44 by dakaymak          #+#    #+#             */
/*   Updated: 2026/08/08 22:44:38 by dakaymak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <stdio.h>
#include <unistd.h>

int	eating_condition(t_shared *data, t_philo *array)
{
	int	i;
	int	condition_filled;

	i = 0;
	condition_filled = 0;
	if (data->input->nb_of_meal < 0)
		return (0);
	while (i < data->input->p_nb && condition_filled < data->input->p_nb)
	{
		pthread_mutex_lock(&(array[i].meal_mutex));
		if (array[i].meals_nb >= data->input->nb_of_meal)
		{
			pthread_mutex_unlock(&(array[i].meal_mutex));
			condition_filled++;
			i++;
		}
		else
		{
			pthread_mutex_unlock(&(array[i].meal_mutex));
			return (0);
		}
	}
	return (1);
}

void	set_stop_trigger(t_shared *data, int i, int choice)
{
	pthread_mutex_lock(&(data->stop_mutex));
	data->stop_trigger = 1;
	pthread_mutex_unlock(&(data->stop_mutex));
	if (choice == 1)
	{
		pthread_mutex_lock(&(data->print_mutex));
		printf("%lld %d %s", get_timestamp(data), i + 1, "died\n");
		pthread_mutex_unlock(&(data->print_mutex));
	}
}

void	*monitor_routine(void *arg)
{
	int			i;
	t_shared	*data;
	t_philo		*array;

	data = (t_shared *)arg;
	array = data->philo_array;
	while (1)
	{
		i = 0;
		while (i < data->input->p_nb)
		{
			if (is_dead(&(array[i])))
			{
				set_stop_trigger(data, i, 1);
				return (NULL);
			}
			i++;
		}
		if (eating_condition(data, array))
		{
			set_stop_trigger(data, i - 1, 2);
			return (NULL);
		}
		usleep(10);
	}
}
