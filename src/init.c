/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 12:10:39 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 12:11:41 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

bool	init_data(t_data *data)
{
	data->philos = malloc(sizeof(t_philo) * data->arg.philo_count);
	if (!data->philos)
		return (false);
	data->forks = malloc(sizeof(pthread_mutex_t) * data->arg.philo_count);
	if (!data->forks)
		return (free(data->philos), false);
	data->simul_stop = false;
	data->philo_times_ate = 0;
	if (pthread_mutex_init(&data->write_lock, NULL) != 0
		|| pthread_mutex_init(&data->ate_count_lock, NULL) != 0
		|| pthread_mutex_init(&data->simul_lock, NULL) != 0)
		return (free(data->philos), free(data->forks), false);
	return (true);
}

bool	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->arg.philo_count)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meal_count = 0;
		data->philos[i].last_meal = get_time_ms();
		data->philos[i].ate_enough = false;
		data->philos[i].data = data;
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (false);
		if (pthread_mutex_init(&data->philos[i].meal_lock, NULL) != 0)
			return (false);
		data->philos[i].fork_left = &data->forks[i];
		data->philos[i].fork_right = &data->forks[(i + 1) \
		% data->arg.philo_count];
		i++;
	}
	return (true);
}

bool	init_args(t_args *args, char **av)
{
	args->philo_count = ft_atol(av[1]);
	if (args->philo_count <= 0)
	{
		printf(RED"Number of philo has to be 1 minmum!\n"RESET);
		return (false);
	}
	args->time_die = ft_atol(av[2]);
	args->time_eat = ft_atol(av[3]);
	args->time_sleep = ft_atol(av[4]);
	if (av[5] && ft_atol(av[5]) == 0)
	{
		printf(RED"Number of eat has to be more than 0!\n"RESET);
		return (false);
	}
	if (av[5])
		args->nb_eat = ft_atol(av[5]);
	else
		args->nb_eat = 0;
	return (true);
}
