/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/27 14:26:55 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/15 21:51:23 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/philo.h"

void	ft_putstr_fd(char *s, int fd)
{
	size_t	i;

	i = 0;
	while (s[i] != '\0')
	{
		write(fd, &s[i], 1);
		i++;
	}
}

int	ft_isdigit(int c)
{
	if (c >= 48 && c <= 57)
		return (1);
	return (0);
}

static void	atol_parse(char *str, int *i, int *sign)
{
	*sign = 1;
	*i = 0;
	while ((str[*i] >= '\t' && str[*i] <= '\r') || str[*i] == ' ')
		(*i)++;
	if (str[*i] == '+' || str[*i] == '-')
	{
		if (str[*i] == '-')
			*sign *= -1;
		(*i)++;
	}
}

long	ft_atol(char *str)
{
	int		i;
	int		sign;
	long	result;

	result = 0;
	atol_parse(str, &i, &sign);
	while (str[i] >= '0' && str[i] <= '9')
	{
		if (result > LONG_MAX / 10
			|| (result == LONG_MAX / 10 && (str[i] - '0')))
		{
			if (sign == 1)
				return (LONG_MAX);
			else
				return (LONG_MIN);
		}
		result = result * 10 + str[i] - '0';
		i++;
	}
	return (sign * result);
}

int	count_words(char *s, char sep)
{
	int	counter;
	int	flag;
	int	i;

	counter = 0;
	flag = 0;
	i = 0;
	while (s[i])
	{
		if (s[i] != sep && flag == 0)
		{
			flag = 1;
			counter++;
		}
		else if (s[i] == sep)
			flag = 0;
		i++;
	}
	return (counter);
}
