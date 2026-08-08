/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dakaymak <dakaymak@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 20:13:39 by dakaymak          #+#    #+#             */
/*   Updated: 2026/08/08 22:44:08 by dakaymak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <pthread.h>
#include <unistd.h>

void	cleanup_error(t_shared *data, t_info *input, int error_token)
{
	int	i;

	free_with_protection(data->fork_array);
	if (error_token == 1)
		return ;
	i = 0;
	pthread_mutex_destroy(&(data->print_mutex));
	pthread_mutex_destroy(&(data->stop_mutex));
	while (data->philo_array && i < input->p_nb)
	{
		pthread_mutex_destroy(&(data->philo_array[i].meal_mutex));
		i++;
	}
	free_with_protection(data->philo_array);
	free_with_protection(data);
	free_with_protection(input);
}

t_info	*input_setup(int ac, char *av[])
{
	t_info		*input;
	int			error_token;

	while (--ac >= 1)
	{
		if (!ft_strisnum(av[ac]))
		{
			write(2, "All arguments character should be numerical only\n", 44);
			return (NULL);
		}
	}
	input = (t_info *)ft_calloc(1, sizeof(t_info));
	if (!input)
		return (NULL);
	error_token = init_info(input, av);
	if (error_token)
	{
		free(input);
		return (NULL);
	}
	return (input);
}

t_shared	*data_setup(t_info *input)
{
	int			error_token;
	t_shared	*data;

	data = (t_shared *)ft_calloc(1, sizeof(t_shared));
	if (!data)
	{
		free(input);
		return (NULL);
	}
	error_token = init_shared(data, input);
	if (error_token)
	{
		cleanup_error(data, input, error_token);
		return (NULL);
	}
	return (data);
}

int	main(int ac, char *av[])
{
	t_info		*input;
	t_shared	*data;
	pthread_t	monitor_thread;

	if ((ac < 5 || ac > 6) || !av || !av[1] || !av[2] || !av[3] || !av[4])
		return (1);
	input = input_setup(ac, av);
	if (!input)
		return (1);
	data = data_setup(input);
	if (!data)
		return (1);
	data->start_time = get_current_time();
	if (input->p_nb == 1)
		pthread_create(&(data->philo_array[0].thread),
			NULL, one_philo, &(data->philo_array[0]));
	else
	{
		ft_thread_create(input, data);
		pthread_create(&(monitor_thread), NULL, monitor_routine, data);
		pthread_join(monitor_thread, NULL);
	}
	ft_thread_waiting(input, data);
	full_cleanup(data, input);
	return (1);
}
