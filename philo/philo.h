/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:10:55 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/11 11:10:58 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>
# include <string.h>

# define CHECK_NUM "\033[0;34mInvalid argument: Not a valid Number\n\033[0m"
# define NOT_VALID "\033[0;31mInvalid number of arguments\n\033[0m"
# define NUM "\033[0;31mError: Number of philosophers [1 : 200]\n\033[0m"
# define NEG "\033[0;31mError: values must be positive\n\033[0m"
# define MEALS "\033[0;31mError: Number of meals must be positive\n\033[0m"
# define LG "\033[0;31mError: Number not in the range [1 -> LONG_MAX]\n\033[0m"

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		start_time;
	long long		last_eat_time;
	int				left_fork;
	int				right_fork;
	pthread_t		thread_id;
	struct s_data	*data;
}	t_philo;

typedef struct s_data
{
	int				num_philo;
	long long		time_to_sleep;
	long long		time_to_die;
	long long		time_to_eat;
	long long		nb_meals;
	int				sim_run;
	long long		start_time;
	pthread_t		monitor;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	data_mutex;
	pthread_mutex_t	meal_mutex;
	t_philo			*philos;
}	t_data;

int			in_sim(t_data *data, int ac, char **av);
long long	curr_time(void);
void		time_to_wait(long long duration_ms, t_data *data);
long		ft_atoi(char *str);
int			check_args(int ac, char **av);
int			ft_strcmp(char *s1, char *s2);
int			start_sim(t_data *data);
void		*life_philo(void *arg);
void		*death_monitor(void *arg);
int			take_forks(t_philo *philo, int fork_1, int fork_2);
void		eat(t_philo *philo);
void		sleep_and_think(t_philo *philo);
void		drop_forks(t_philo *philo);
void		print_status(t_philo *philo, char *status);
int			is_sim_run(t_data *data);
int			check_death(t_data *data, int i);
int			check_meals(t_data *data, int i);
void		end_sim(t_data *data);
void		destroy_mutex(t_data *data);
void		ft_free(t_data *data);
int			in_philos(t_data *data);

#endif