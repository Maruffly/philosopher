/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/30 14:30:15 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 12:11:33 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

static bool	is_valid_input(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '\0')
		return (false);
	while (str[i] == ' ')
		i++;
	if (str[i] == '-')
	{
		ft_putstr_fd(RED"Argument must be a positive value!\n"RESET, 2);
		return (false);
	}
	if (str[i] == '+')
		i++;
	if (count_words(str, ' ') != 1)
	{
		ft_putstr_fd(RED"ONE NUMBER/input!\n"RESET, 2);
		return (false);
	}
	while (!ft_isdigit(str[i]))
	{
		ft_putstr_fd(RED"Argument must be a number!\n"RESET, 2);
		return (false);
	}
	return (true);
}

static bool	is_valid_number(char **inputs)
{
	size_t	i;
	long	num;

	i = 1;
	while (inputs[i])
	{
		num = ft_atol(inputs[i]);
		if (num < INT_MIN || num > INT_MAX)
		{
			ft_putstr_fd(RED"An INT PLEAAAAASE!\n"RESET, 2);
			return (false);
		}
		if (!is_valid_input(inputs[i]))
			return (false);
		i++;
	}
	return (true);
}

bool	check_inputs(char **inputs, int ac)
{
	if (ac < 5 || ac >= 7)
	{
		ft_putstr_fd(RED"Wrong number of argument!\n\n"RESET, 2);
		ft_putstr_fd(GREEN"Usage :\n"RESET, 2);
		ft_putstr_fd(GREEN"<nb_of_philo> <time_to_die> <time_to_eat> \
<time_to_sleep> <[nb_of_times_each_philo_must_eat]>\n"RESET, 2);
		return (false);
	}
	else if (!is_valid_number(inputs))
		return (false);
	return (true);
}
