/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_philo.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/21 15:21:24 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/23 20:17:54 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo_bonus.h"

long long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000LL) + (tv.tv_usec / 1000));
}

void	smart_sleep(long long time)
{
	long long	start;
	long long	cur;

	start = get_time_ms();
	while (1)
	{
		cur = get_time_ms();
		if (cur - start >= time)
			break ;
		usleep(100);
	}
}

void	print_status(t_philo *philo, int id, char *msg)
{
	long long	cur_time;

	sem_wait(philo->write_sem);
	cur_time = get_time_ms() - philo->args->time_start;
	printf(GREEN BOLD"%lld"RESET, cur_time);
	printf(" %d", id);
	printf(" %s\n", msg);
	usleep(100);
	sem_post(philo->write_sem);
}
