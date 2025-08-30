/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/17 14:12:57 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 11:26:28 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

void	*check_death(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (!philo->is_dead)
	{
		sem_wait(philo->meal_sem);
		if (get_time_ms() - philo->last_meal > philo->args->time_die)
		{
			sem_wait(philo->write_sem);
			printf(RED"%lld %d %s\n"RESET, get_time_ms() \
			- philo->args->time_start, philo->id, "died");
			sem_post(philo->boogeyman);
			sem_post(philo->meal_sem);
			end_simulation(philo, 1);
		}
		sem_post(philo->meal_sem);
		usleep(1000);
	}
	return (NULL);
}

void	wait_philo_meal(t_data *data, bool is_dead)
{
	int	i;

	i = -1;
	while (++i < data->args.philo_count)
		waitpid(data->pids[i], NULL, 0);
	if (!is_dead && data->args.nb_eat > 0)
		printf(CYAN"Meal(s)/philos = %d\n"RESET, data->args.nb_eat);
}

void	monitor(t_data *data)
{
	int		i;
	int		status;
	int		finished_eating;
	bool	is_dead;

	is_dead = false;
	finished_eating = 0;
	i = -1;
	while (finished_eating < data->args.philo_count)
	{
		waitpid(-1, &status, 0);
		if (WEXITSTATUS(status) == 1)
		{
			is_dead = true;
			i = -1;
			while (++i < data->args.philo_count)
				if (data->pids[i] > 0)
					kill(data->pids[i], SIGKILL);
			break ;
		}
		else if (WEXITSTATUS(status) == 2)
			finished_eating++;
	}
	wait_philo_meal(data, is_dead);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (!check_inputs(av, ac))
		return (EXIT_FAILURE);
	if (!check_args(av))
		return (EXIT_FAILURE);
	if (!init_args(&data, av))
	{
		clean_free_msg(&data, RED"Failed to init data!\n"RESET);
		return (EXIT_FAILURE);
	}
	if (!init_semaphores(&data))
	{
		clean_free_msg(&data, RED"Failed to init semaphores!\n"RESET);
		return (EXIT_FAILURE);
	}
	if (!init_philosophers(&data))
	{
		clean_free_msg(&data, RED"Failed to create philos!\n"RESET);
		return (EXIT_FAILURE);
	}
	monitor(&data);
	clean_free_msg(&data, GREEN BOLD"End of simulation!"RESET);
	return (EXIT_SUCCESS);
}
