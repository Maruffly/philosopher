/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_free.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/27 12:12:47 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/12 17:23:22 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	clean_free_msg(t_data *data, char *msg)
{
	int	i;

	i = 0;
	if (!data)
		return ;
	printf("%s\n", msg);
	while (i < data->arg.philo_count)
	{
		if (data->philos)
			pthread_mutex_destroy(&data->philos[i].meal_lock);
		if (data->forks)
			pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&data->simul_lock);
	pthread_mutex_destroy(&data->write_lock);
	pthread_mutex_destroy(&data->ate_count_lock);
	if (data->philos)
		free(data->philos);
	if (data->forks)
		free(data->forks);
}
