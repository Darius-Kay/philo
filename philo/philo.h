/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dakaymak <dakaymak@42angouleme.fr>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 20:29:07 by dakaymak          #+#    #+#             */
/*   Updated: 2026/08/08 22:34:13 by dakaymak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdlib.h>
# include <pthread.h>

typedef struct s_info
{
	int	p_nb;
	int	time_td;
	int	time_te;
	int	time_ts;
	int	nb_of_meal;
}	t_info;

typedef struct s_shared
{
	long long		start_time;
	int				stop_trigger;
	t_info			*input;
	struct s_philo	*philo_array;
	pthread_mutex_t	*fork_array;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	stop_mutex;
}	t_shared;

typedef struct s_philo
{
	int				id;
	int				meals_nb;
	long long		last_meal;
	t_shared		*data;
	pthread_t		thread;
	pthread_mutex_t	meal_mutex;
	pthread_mutex_t	*l_fork;
	pthread_mutex_t	*r_fork;
}	t_philo;

//function
void		*ft_calloc(size_t nmemb, size_t size);
int			ft_atoi(const char *nptr);
int			init_info(t_info *input, char *av[]);
int			init_shared(t_shared *data, t_info *input);
int			ft_strisnum(char *str);
void		free_with_protection(void *ptr);
void		destroy_mutex_array(pthread_mutex_t *array, int array_len);
void		full_cleanup(t_shared *data, t_info *input);
void		*philo_routine(void *arg);
void		ft_thread_create(t_info *input, t_shared *data);
void		ft_thread_waiting(t_info *input, t_shared *data);
void		print_lock_unlock(int ts, int id, char *str, t_philo *philo);
void		last_meal_update(int ts, t_philo *philo);
int			is_dead(t_philo *philo);
long long	get_timestamp(t_shared *data);
long long	get_current_time(void);
void		*monitor_routine(void *arg);
void		ft_thinking(t_info *input);
void		*one_philo(void	*arg);
#endif
