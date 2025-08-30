/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jmaruffy <jmaruffy@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/27 11:41:36 by jmaruffy          #+#    #+#             */
/*   Updated: 2024/10/24 11:26:06 by jmaruffy         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <sys/wait.h>
# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include <unistd.h>
# include <fcntl.h>
# include <semaphore.h>
# include <pthread.h>
# include <limits.h>
# include <sys/time.h>
# include <string.h>
# include <signal.h>

# define FORK_SEM "/sem_forks"
# define ACCESSF_SEM "/sem_accessf"
# define WRITE_SEM "/sem_write"
# define MEAL_SEM "/sem_meal"
# define DEATH_SEM "/sem_boogeyman"

typedef struct s_args
{
	int				philo_count;
	int				time_eat;
	int				time_sleep;
	int				time_die;
	int				nb_eat;
	long long		time_start;
}				t_args;

typedef struct s_philo
{
	int			id;
	pid_t		pid;
	t_args		*args;
	sem_t		*forks;
	sem_t		*meal_sem;
	sem_t		*write_sem;
	sem_t		*boogeyman;
	sem_t		*access_fork;
	bool		ate_enough;
	long long	last_meal;
	bool		is_dead;
	int			meal_count;
}			t_philo;

typedef struct s_data
{
	t_philo	*philos;
	t_args	args;
	sem_t	*access_fork_sem;
	sem_t	*forks_sem;
	sem_t	*write_sem;
	sem_t	*meal_sem;
	sem_t	*boogeyman_sem;
	pid_t	*pids;
	int		philo_times_ate;
	sem_t	ate_count_lock;
}			t_data;

void		kill_all(t_data *data);
void		philo_cleanup(t_philo *philo);
void		clean_free_msg(t_data *data, char *msg);
void		end_simulation(t_philo *philo, int status);

bool		check_args(char **av);
bool		check_inputs(char **inputs, int ac);

void		*check_death(void *arg);
void		philo_routine(t_philo *philo);
void		eat_subroutine(t_philo *philo);

int			init_philosophers(t_data *data);
int			init_args(t_data *data, char **av);
int			init_semaphores(t_data *data);

void		smart_sleep(long long time);
void		print_status(t_philo *philo, int id, char *msg);
long long	get_time_ms(void);

long		ft_atol(char *str);
int			count_words(char *s, char sep);
int			ft_isdigit(int c);
void		ft_putstr_fd(char *s, int fd);

# define GREEN				"\033[0;32m"
# define RED				"\033[1;31m"
# define CYAN				"\033[1;96m"
# define BLUE				"\033[34m"
# define YELLOW				"\033[33m"
# define ORANGE				"\033[0;93m"
# define BOLD				"\033[1m"
# define RESET				"\033[0m"

#endif
