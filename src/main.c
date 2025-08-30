/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/27 11:46:17 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 12:16:22 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	*one_philo(t_data *data, t_philo *philo)
{
	print_status(data, philo->id, YELLOW"has taken a fork"RESET);
	smart_sleep(data->arg.time_die, data);
	print_status(data, philo->id, RED"died"RESET);
	data->simul_stop = true;
	return (NULL);
}

bool	start_simulation(t_data *data)
{
	int	i;

	i = 0;
	data->arg.time_start = get_time_ms();
	while (i < data->arg.philo_count)
	{
		if (pthread_create(&data->philos[i].thread, NULL, \
		philo_routine, &data->philos[i]) != 0)
		{
			printf(RED"Failed to create thread for \
			philosopher %d\n"RESET, i + 1);
			return (false);
		}
		i++;
	}
	if (data->arg.philo_count > 1)
	{
		if (pthread_create(&data->boogeyman, \
		NULL, boogeyman_routine, data) != 0)
		{
			printf(RED"Failed to create thread for the bogeyman\n"RESET);
			return (false);
		}
	}
	return (true);
}

void	stop_simulation(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->arg.philo_count)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
	if (data->arg.philo_count > 1)
		pthread_join(data->boogeyman, NULL);
	clean_free_msg(data, GREEN BOLD"End of simulation\n"RESET);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (!check_inputs(av, ac))
		return (EXIT_FAILURE);
	if (!init_args(&data.arg, av))
		return (EXIT_FAILURE);
	if (!init_data(&data))
	{
		clean_free_msg(&data, RED"Failed to init data!\n"RESET);
		return (EXIT_FAILURE);
	}
	if (!init_philos(&data))
	{
		clean_free_msg(&data, RED"Failed to init philo!\n"RESET);
		return (EXIT_FAILURE);
	}
	if (!start_simulation(&data))
	{
		clean_free_msg(&data, RED"Failed to start simulation!\n"RESET);
		return (EXIT_FAILURE);
	}
	stop_simulation(&data);
	return (EXIT_SUCCESS);
}
