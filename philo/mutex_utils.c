/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mutex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dakaymak <dakaymak@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 19:09:27 by dakaymak          #+#    #+#             */
/*   Updated: 2026/08/08 22:44:52 by dakaymak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <pthread.h>
#include <stdio.h>

void	print_lock_unlock(int ts, int id, char *str, t_philo *philo)
{
	pthread_mutex_lock(&(philo->data->stop_mutex));
	if (philo->data->stop_trigger)
	{
		pthread_mutex_unlock(&(philo->data->stop_mutex));
		return ;
	}
	pthread_mutex_unlock(&(philo->data->stop_mutex));
	pthread_mutex_lock(&(philo->data->print_mutex));
	printf("%d %d %s", ts, id, str);
	pthread_mutex_unlock(&(philo->data->print_mutex));
}

void	last_meal_update(int ts, t_philo *philo)
{
	pthread_mutex_lock(&(philo->meal_mutex));
	philo->last_meal = ts;
	philo->meals_nb++;
	pthread_mutex_unlock(&(philo->meal_mutex));
}

void	destroy_mutex_array(pthread_mutex_t *array, int array_len)
{
	int	i;

	i = 0;
	while (i <= array_len)
	{
		pthread_mutex_destroy(&array[i]);
		i++;
	}
}

void	full_cleanup(t_shared *data, t_info *input)
{
	int	i;

	i = 0;
	destroy_mutex_array(data->fork_array, input->p_nb - 1);
	free_with_protection(data->fork_array);
	pthread_mutex_destroy(&(data->print_mutex));
	pthread_mutex_destroy(&(data->stop_mutex));
	while (i < input->p_nb)
	{
		pthread_mutex_destroy(&(data->philo_array[i].meal_mutex));
		i++;
	}
	free_with_protection(data->philo_array);
	free_with_protection(data);
	free_with_protection(input);
}
