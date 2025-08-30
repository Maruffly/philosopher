/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_state.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 20:44:18 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 12:08:28 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	think(t_philo	*philo, t_data *data)
{
	long long	think_time;
	bool		has_finished;

	if (check_simul_stop(data))
		return ;
	pthread_mutex_lock(&philo->meal_lock);
	has_finished = (data->arg.nb_eat > 0
			&& philo->meal_count >= data->arg.nb_eat);
	pthread_mutex_unlock(&philo->meal_lock);
	if (has_finished)
		think_time = calculate_think_time(philo, data);
	else
		think_time = calculate_think_time(philo, data);
	print_status(data, philo->id, CYAN"is thinking"RESET);
	smart_sleep(think_time, data);
}

void	eat_sleep_action(t_data *data, t_philo *philo,
pthread_mutex_t *first_fork, pthread_mutex_t *second_fork)
{
	pthread_mutex_lock(first_fork);
	print_status(data, philo->id, ORANGE"has taken a fork"RESET);
	pthread_mutex_lock(second_fork);
	print_status(data, philo->id, ORANGE"has taken a fork"RESET);
	pthread_mutex_lock(&philo->meal_lock);
	philo->last_meal = get_time_ms();
	philo->meal_count++;
	pthread_mutex_unlock(&philo->meal_lock);
	print_status(data, philo->id, YELLOW"is eating"RESET);
	smart_sleep(data->arg.time_eat, data);
	pthread_mutex_unlock(first_fork);
	pthread_mutex_unlock(second_fork);
}

void	assign_fork_execute(t_philo *philo, t_data *data)
{
	pthread_mutex_t	*first_fork;
	pthread_mutex_t	*second_fork;

	first_fork = philo->fork_left;
	second_fork = philo->fork_right;
	pthread_mutex_lock(&philo->meal_lock);
	if (data->arg.nb_eat > 0 && philo->meal_count >= data->arg.nb_eat)
	{
		pthread_mutex_unlock(&philo->meal_lock);
		return ;
	}
	pthread_mutex_unlock(&philo->meal_lock);
	if (philo->id % 2 == 0)
	{
		first_fork = philo->fork_right;
		second_fork = philo->fork_left;
	}
	eat_sleep_action(data, philo, first_fork, second_fork);
}

static void	check_print_ate(t_data *data, bool all_ate, int total_meals)
{
	if (all_ate && total_meals >= (data->arg.philo_count * data->arg.nb_eat))
	{
		pthread_mutex_lock(&data->simul_lock);
		if (!data->simul_stop)
		{
			data->simul_stop = true;
			printf(CYAN"Eat/philos = %d\n"RESET, data->arg.nb_eat);
		}
		pthread_mutex_unlock(&data->simul_lock);
	}
}

bool	check_all_ate(t_data *data)
{
	int		i;
	int		total_meals;
	bool	all_ate;

	all_ate = true;
	total_meals = 0;
	i = -1;
	pthread_mutex_lock(&data->ate_count_lock);
	while (++i < data->arg.philo_count)
	{
		pthread_mutex_lock(&data->philos[i].meal_lock);
		if (data->philos[i].meal_count < data->arg.nb_eat)
			all_ate = false;
		total_meals += data->philos[i].meal_count;
		pthread_mutex_unlock(&data->philos[i].meal_lock);
	}
	check_print_ate(data, all_ate, total_meals);
	pthread_mutex_unlock(&data->ate_count_lock);
	return (all_ate);
}
