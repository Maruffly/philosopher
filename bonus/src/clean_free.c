/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_free.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 17:11:06 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 11:18:39 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

void	philo_cleanup(t_philo *philo)
{
	if (philo->forks)
	{
		sem_close(philo->forks);
		unlink(FORK_SEM);
	}
	if (philo->write_sem)
	{
		sem_close(philo->write_sem);
		unlink(WRITE_SEM);
	}
	if (philo->access_fork)
	{
		sem_close(philo->access_fork);
		unlink(ACCESSF_SEM);
	}
	if (philo->meal_sem)
	{
		sem_close(philo->meal_sem);
		unlink(MEAL_SEM);
	}
	if (philo->boogeyman)
	{
		sem_close(philo->boogeyman);
		unlink(DEATH_SEM);
	}
}

static void	close_unlink(t_data *data)
{
	if (data->forks_sem)
	{
		sem_close(data->forks_sem);
		unlink(FORK_SEM);
	}
	if (data->write_sem)
	{
		sem_close(data->write_sem);
		unlink(WRITE_SEM);
	}
	if (data->meal_sem)
	{
		sem_close(data->meal_sem);
		unlink(MEAL_SEM);
	}
	if (data->boogeyman_sem)
	{
		sem_close(data->boogeyman_sem);
		unlink(DEATH_SEM);
	}
	if (data->access_fork_sem)
	{
		sem_close(data->access_fork_sem);
		unlink(ACCESSF_SEM);
	}
}

void	clean_free_msg(t_data *data, char *msg)
{
	int	i;

	i = -1;
	printf("%s\n", msg);
	while (++i < data->args.philo_count)
	{
		if (data->pids && data->pids[i] > 0)
		{
			kill(data->pids[i], SIGTERM);
			waitpid(data->pids[i], NULL, 0);
		}
	}
	close_unlink(data);
	if (data->pids)
		free(data->pids);
	if (data->philos)
		free(data->philos);
}

void	end_simulation(t_philo *philo, int status)
{
	philo_cleanup(philo);
	exit(status);
}
