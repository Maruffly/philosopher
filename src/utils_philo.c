/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_philo.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/03 15:53:47 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/22 16:45:44 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

long long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000));
}

void	smart_sleep(long long time, t_data *data)
{
	long long	start;

	start = get_time_ms();
	while (get_time_ms() - start < time)
	{
		check_simul_stop(data);
		usleep(50);
	}
}

void	print_status(t_data *data, int id, char *msg)
{
	long long	cur_time;

	pthread_mutex_lock(&data->write_lock);
	cur_time = get_time_ms() - data->arg.time_start;
	pthread_mutex_lock(&data->simul_lock);
	if (!data->simul_stop)
	{
		printf(GREEN BOLD"%lld"RESET, cur_time);
		printf(" %d", id);
		printf(" %s\n", msg);
	}
	pthread_mutex_unlock(&data->simul_lock);
	pthread_mutex_unlock(&data->write_lock);
}

bool	check_simul_stop(t_data *data)
{
	pthread_mutex_lock(&data->simul_lock);
	if (data->simul_stop)
	{
		pthread_mutex_unlock(&data->simul_lock);
		return (true);
	}
	pthread_mutex_unlock(&data->simul_lock);
	return (false);
}

long long	calculate_think_time(t_philo *philo, t_data *data)
{
	long long	time_since_last_meal;
	long long	time_to_wait;

	pthread_mutex_lock(&philo->meal_lock);
	time_since_last_meal = get_time_ms() - philo->last_meal;
	pthread_mutex_unlock(&philo->meal_lock);
	time_to_wait = (data->arg.philo_count - 1) * data->arg.time_eat;
	if (time_to_wait + time_since_last_meal > data->arg.time_die)
		time_to_wait = data->arg.time_die - time_since_last_meal - 10;
	if (time_to_wait > 0)
		return (time_to_wait);
	else
		return (0);
}
