/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/27 11:41:36 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 12:18:05 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include <unistd.h>
# include <pthread.h>
# include <limits.h>
# include <sys/time.h>

typedef struct s_philo
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	*fork_left;
	pthread_mutex_t	*fork_right;
	pthread_mutex_t	meal_lock;
	bool			ate_enough;
	long long		last_meal;
	int				meal_count;
	struct s_data	*data;
}			t_philo;

typedef struct s_args
{
	int				philo_count;
	int				time_eat;
	int				time_sleep;
	int				time_die;
	int				nb_eat;
	long long		time_start;
}				t_args;

typedef struct s_data
{
	t_philo			*philos;
	t_args			arg;
	pthread_mutex_t	*forks;
	pthread_mutex_t	write_lock;
	pthread_mutex_t	simul_lock;
	pthread_mutex_t	death_lock;
	pthread_t		boogeyman;
	bool			simul_stop;
	int				philo_times_ate;
	pthread_mutex_t	ate_count_lock;
}			t_data;

bool		check_inputs(char **inputs, int ac);

bool		init_data(t_data *data);
bool		init_philos(t_data *data);
bool		init_args(t_args *args, char **av);

long long	get_time_ms(void);
void		smart_sleep(long long time, t_data *data);
void		print_status(t_data *data, int id, char *msg);

long long	calculate_think_time(t_philo *philo, t_data *data);
bool		check_all_ate(t_data *data);
bool		check_simul_stop(t_data *data);

void		*philo_routine(void *arg);
void		*boogeyman_routine(void *arg);
void		*one_philo(t_data *data, t_philo *philo);

void		think(t_philo *philo, t_data *data);
void		assign_fork_execute(t_philo *philo, t_data *data);

void		clean_free_msg(t_data *data, char *msg);

void		ft_putstr_fd(char *s, int fd);
int			ft_isdigit(int c);
long		ft_atol(char *str);
int			count_words(char *s, char sep);

# define GREEN				"\033[0;32m"
# define RED				"\033[1;31m"
# define CYAN				"\033[1;96m"
# define BLUE				"\033[34m"
# define YELLOW				"\033[33m"
# define ORANGE				"\033[0;93m"
# define BOLD				"\033[1m"
# define RESET				"\033[0m"

#endif
