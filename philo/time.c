/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dakaymak <dakaymak@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/08 16:30:50 by dakaymak          #+#    #+#             */
/*   Updated: 2026/08/08 22:45:24 by dakaymak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>

long long	get_current_time(void)
{
	struct timeval	time_value;
	long long		current_time_ms;

	gettimeofday(&time_value, NULL);
	current_time_ms = (long long)time_value.tv_sec * 1000
		+ (long long)time_value.tv_usec / 1000;
	return (current_time_ms);
}

long long	get_timestamp(t_shared *data)
{
	long long	timestamp;

	timestamp = get_current_time() - data->start_time;
	return (timestamp);
}

int	is_dead(t_philo *philo)
{
	long long	eat_time_delta;

	pthread_mutex_lock(&(philo->meal_mutex));
	eat_time_delta = get_timestamp(philo->data) - philo->last_meal;
	pthread_mutex_unlock(&(philo->meal_mutex));
	if (eat_time_delta >= philo->data->input->time_td)
		return (1);
	return (0);
}

void	ft_thinking(t_info *input)
{
	int	time_td;
	int	time_te;
	int	time_ts;
	int	time_to_think;

	time_td = input->time_td;
	time_te = input->time_te;
	time_ts = input->time_ts;
	time_to_think = time_td - time_te - time_ts;
	if (time_to_think > 0)
		usleep(time_to_think / 2 * 1000);
}
