/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dakaymak <dakaymak@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/05 19:28:05 by dakaymak          #+#    #+#             */
/*   Updated: 2026/08/08 22:44:23 by dakaymak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <pthread.h>

int	init_arrays(pthread_mutex_t *array, int nb_of_philo)
{
	int	i;
	int	error_token;

	i = 0;
	if (!array)
		return (1);
	while (i < nb_of_philo)
	{
		error_token = pthread_mutex_init(&(array[i]), NULL);
		if (error_token != 0)
		{
			destroy_mutex_array(array, i);
			return (2);
		}
		i++;
	}
	return (0);
}

int	init_info(t_info *input, char *av[])
{
	input->p_nb = ft_atoi(av[1]);
	input->time_td = ft_atoi(av[2]);
	input->time_te = ft_atoi(av[3]);
	input->time_ts = ft_atoi(av[4]);
	if (av[5])
		input->nb_of_meal = ft_atoi(av[5]);
	else
		input->nb_of_meal = -1;
	if (input->p_nb <= 0 || input->time_td < 60
		|| input->time_te < 60 || input->time_ts < 60
		|| (av[5] && input->nb_of_meal <= 0))
		return (1);
	return (0);
}

static int	init_fork(t_shared *data, t_info *input)
{
	int	error;

	data->input = input;
	data->fork_array = ft_calloc(input->p_nb, sizeof(pthread_mutex_t));
	if (!data->fork_array)
		return (2);
	error = init_arrays(data->fork_array, input->p_nb);
	if (error > 0)
		return (1);
	return (0);
}

int	init_philo_array(t_shared *data, t_info *input)
{
	int		i;
	int		etoken;

	data->philo_array = (t_philo *)ft_calloc(input->p_nb, sizeof(t_philo));
	if (!data->philo_array)
		return (1);
	i = 0;
	while (i < input->p_nb)
	{
		data->philo_array[i].id = i + 1;
		data->philo_array[i].meals_nb = 0;
		data->philo_array[i].last_meal = 0;
		data->philo_array[i].data = data;
		etoken = pthread_mutex_init(&(data->philo_array[i].meal_mutex), NULL);
		if (etoken)
			return (2);
		data->philo_array[i].l_fork = &(data->fork_array[i]);
		data->philo_array[i].r_fork
			= &(data->fork_array[(i + 1) % input->p_nb]);
		i++;
	}
	return (0);
}

int	init_shared(t_shared *data, t_info *input)
{
	int	error_token;

	error_token = init_fork(data, input);
	if (error_token)
		return (1);
	pthread_mutex_init(&(data->print_mutex), NULL);
	pthread_mutex_init(&(data->stop_mutex), NULL);
	error_token = init_philo_array(data, input);
	if (error_token)
		return (2);
	return (0);
}
