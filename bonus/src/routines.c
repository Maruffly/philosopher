/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routines.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 20:44:18 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 11:21:22 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

void	one_philo(t_philo *philo)
{
	if (philo->args->philo_count == 1)
	{
		print_status(philo, philo->id, ORANGE"has taken a fork"RESET);
		smart_sleep(philo->args->time_die);
		print_status(philo, philo->id, RED"died"RESET);
		end_simulation(philo, 1);
	}
}

static void	eat_sleep(t_philo *philo)
{
	while (1)
	{
		eat_subroutine(philo);
		if (philo->args->nb_eat > 0 && philo->meal_count == philo->args->nb_eat)
			break ;
		print_status(philo, philo->id, BLUE"is sleeping"RESET);
		smart_sleep(philo->args->time_sleep);
		print_status(philo, philo->id, CYAN"is thinking"RESET);
	}
}

void	philo_routine(t_philo *philo)
{
	pthread_t	death_thread;

	if (philo->id % 2 == 0)
		smart_sleep(1);
	one_philo(philo);
	if (pthread_create(&death_thread, NULL, check_death, philo) != 0)
		end_simulation(philo, 1);
	pthread_detach(death_thread);
	eat_sleep(philo);
	end_simulation(philo, 2);
}

void	eat_subroutine(t_philo *philo)
{
	sem_wait(philo->access_fork);
	sem_wait(philo->forks);
	print_status(philo, philo->id, ORANGE"has taken a fork"RESET);
	sem_wait(philo->forks);
	print_status(philo, philo->id, ORANGE"has taken a fork"RESET);
	sem_post(philo->access_fork);
	sem_wait(philo->meal_sem);
	philo->last_meal = get_time_ms();
	philo->meal_count++;
	print_status(philo, philo->id, YELLOW"is eating"RESET);
	sem_post(philo->meal_sem);
	smart_sleep(philo->args->time_eat);
	sem_post(philo->forks);
	sem_post(philo->forks);
}
