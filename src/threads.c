/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/27 16:21:08 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 12:47:10 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static void	philo_subroutine(t_data *data, t_philo *philo, bool has_finished)
{
	while (!check_simul_stop(data))
	{
		pthread_mutex_lock(&philo->meal_lock);
		if (data->arg.nb_eat > 0 && philo->meal_count == data->arg.nb_eat)
		{
			has_finished = true;
			pthread_mutex_unlock(&philo->meal_lock);
			break ;
		}
		pthread_mutex_unlock(&philo->meal_lock);
		if (!check_simul_stop(data))
			assign_fork_execute(philo, data);
		if (!has_finished && !check_simul_stop(data))
		{
			print_status(data, philo->id, BLUE"is sleeping"RESET);
			smart_sleep(data->arg.time_sleep, data);
		}
		if (!check_simul_stop(data))
			think(philo, data);
	}
}

static void	check_death(t_data *data, int i)
{
	long long	cur_time;

	while (++i < data->arg.philo_count)
	{
		pthread_mutex_lock(&data->philos[i].meal_lock);
		cur_time = get_time_ms();
		if (cur_time - data->philos[i].last_meal > data->arg.time_die)
		{
			pthread_mutex_lock(&data->simul_lock);
			if (!data->simul_stop)
			{
				data->simul_stop = true;
				pthread_mutex_unlock(&data->simul_lock);
				printf(RED"%lld %d %s\n"RESET, get_time_ms() \
				- data->arg.time_start, data->philos[i].id, "died");
				pthread_mutex_unlock(&data->philos[i].meal_lock);
				return ;
			}
			pthread_mutex_unlock(&data->simul_lock);
		}
		pthread_mutex_unlock(&data->philos[i].meal_lock);
		if (!data->simul_stop && data->arg.nb_eat > 0 && check_all_ate(data))
			return ;
		usleep(100);
	}
}

void	*boogeyman_routine(void *arg)
{
	t_data		*data;
	int			i;

	i = -1;
	data = (t_data *)arg;
	while (1)
	{
		if (check_simul_stop(data))
			break ;
		check_death(data, i);
		usleep(1000);
	}
	return (NULL);
}

void	*philo_routine(void *arg)
{
	t_data	*data;
	t_philo	*philo;
	bool	has_finished;

	has_finished = false;
	philo = (t_philo *)arg;
	data = philo->data;
	if (data->arg.philo_count == 1)
		one_philo(data, philo);
	philo_subroutine(data, philo, has_finished);
	return (NULL);
}
