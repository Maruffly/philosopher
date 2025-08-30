/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 18:24:30 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 11:27:34 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

int	init_semaphores(t_data *data)
{
	sem_unlink(FORK_SEM);
	sem_unlink(ACCESSF_SEM);
	sem_unlink(WRITE_SEM);
	sem_unlink(MEAL_SEM);
	sem_unlink(DEATH_SEM);
	data->forks_sem = sem_open(FORK_SEM, O_CREAT, 0644, data->args.philo_count);
	data->access_fork_sem = sem_open(ACCESSF_SEM, O_CREAT, 0644, 1);
	data->write_sem = sem_open(WRITE_SEM, O_CREAT, 0644, 1);
	data->meal_sem = sem_open(MEAL_SEM, O_CREAT, 0644, 1);
	data->boogeyman_sem = sem_open(DEATH_SEM, O_CREAT, 0644, 1);
	if (data->forks_sem == SEM_FAILED || data->write_sem == SEM_FAILED
		|| data->meal_sem == SEM_FAILED || data->boogeyman_sem == SEM_FAILED
		|| data->access_fork_sem == SEM_FAILED)
		return (0);
	return (1);
}

static bool	create_philo(t_data *data, int i)
{
	data->pids[i] = fork();
	if (data->pids[i] == -1)
		return (false);
	if (data->pids[i] == 0)
	{
		philo_routine(&data->philos[i]);
		exit(0);
	}
	return (true);
}

int	init_philosophers(t_data *data)
{
	int	i;

	i = -1;
	while (++i < data->args.philo_count)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meal_count = 0;
		data->philos[i].last_meal = get_time_ms();
		data->philos[i].ate_enough = false;
		data->philos[i].args = &data->args;
		data->philos[i].forks = data->forks_sem;
		data->philos[i].access_fork = data->access_fork_sem;
		data->philos[i].write_sem = data->write_sem;
		data->philos[i].meal_sem = data->meal_sem;
		data->philos[i].boogeyman = data->boogeyman_sem;
		if (!create_philo(data, i))
			return (0);
		usleep(100);
	}
	return (1);
}

int	init_args(t_data *data, char **av)
{
	memset(data, 0, sizeof(t_data));
	data->args.time_start = get_time_ms();
	data->args.philo_count = ft_atol(av[1]);
	data->args.time_die = ft_atol(av[2]);
	data->args.time_eat = ft_atol(av[3]);
	data->args.time_sleep = ft_atol(av[4]);
	if (av[5])
		data->args.nb_eat = ft_atol(av[5]);
	else
		data->args.nb_eat = -1;
	data->philos = malloc(sizeof(t_philo) * data->args.philo_count);
	data->pids = malloc(sizeof(pid_t) * data->args.philo_count);
	if (!data->philos)
		return (0);
	if (!data->pids)
		return (free(data->philos), 0);
	memset(data->philos, 0, sizeof(t_philo) * data->args.philo_count);
	memset(data->pids, 0, sizeof(pid_t) * data->args.philo_count);
	return (1);
}
