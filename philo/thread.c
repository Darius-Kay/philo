/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dakaymak <dakaymak@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 23:12:14 by dakaymak          #+#    #+#             */
/*   Updated: 2026/08/08 22:45:12 by dakaymak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>

int	ft_sleeping(t_shared *data, int time_ts)
{
	long	target;

	target = get_current_time() + time_ts;
	while (get_current_time() < target)
	{
		pthread_mutex_lock(&(data->stop_mutex));
		if (data->stop_trigger)
		{
			pthread_mutex_unlock(&(data->stop_mutex));
			return (1);
		}
		pthread_mutex_unlock(&(data->stop_mutex));
		usleep(500);
	}
	return (0);
}

void	fork_taking(t_philo *philo, int id, t_shared *data)
{
	if (id % 2 == 0)
	{
		pthread_mutex_lock(philo->r_fork);
		print_lock_unlock(get_timestamp(data), id, "has taken a fork\n", philo);
		pthread_mutex_lock(philo->l_fork);
		print_lock_unlock(get_timestamp(data), id, "has taken a fork\n", philo);
		last_meal_update(get_timestamp(data), philo);
		print_lock_unlock(get_timestamp(data), id, "is eating\n", philo);
		ft_sleeping(philo->data, philo->data->input->time_te);
		pthread_mutex_unlock(philo->r_fork);
		pthread_mutex_unlock(philo->l_fork);
	}
	else
	{
		pthread_mutex_lock(philo->l_fork);
		print_lock_unlock(get_timestamp(data), id, "has taken a fork\n", philo);
		pthread_mutex_lock(philo->r_fork);
		print_lock_unlock(get_timestamp(data), id, "has taken a fork\n", philo);
		last_meal_update(get_timestamp(data), philo);
		print_lock_unlock(get_timestamp(data), id, "is eating\n", philo);
		ft_sleeping(philo->data, philo->data->input->time_te);
		pthread_mutex_unlock(philo->l_fork);
		pthread_mutex_unlock(philo->r_fork);
	}
}

void	*philo_routine(void *arg)
{
	t_philo		*philo;
	t_shared	*data;
	int			id;

	philo = (t_philo *)arg;
	data = philo->data;
	id = philo->id;
	while (1)
	{
		pthread_mutex_lock(&(data->stop_mutex));
		if (data->stop_trigger)
		{
			pthread_mutex_unlock(&(data->stop_mutex));
			break ;
		}
		pthread_mutex_unlock(&(data->stop_mutex));
		fork_taking(philo, id, data);
		print_lock_unlock(get_timestamp(data), id, "is sleeping\n", philo);
		if (ft_sleeping(data, data->input->time_ts))
			return (NULL);
		print_lock_unlock(get_timestamp(data), id, "is thinking\n", philo);
		ft_thinking(data->input);
	}
	return (NULL);
}

void	ft_thread_create(t_info *input, t_shared *data)
{
	int	i;

	i = 0;
	while (i < input->p_nb)
	{
		pthread_create(&(data->philo_array[i].thread),
			NULL, philo_routine, &(data->philo_array[i]));
		i++;
	}
}

void	ft_thread_waiting(t_info *input, t_shared *data)
{
	int	i;

	i = 0;
	while (i < input->p_nb)
	{
		pthread_join(data->philo_array[i].thread, NULL);
		i++;
	}
}
