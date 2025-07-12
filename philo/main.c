/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:10:45 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/11 11:10:48 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	in_mutex(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_philo);
	if (!data->forks)
		return (printf("Memory allocation failed\n"), 1);
	i = 0;
	while (i < data->num_philo)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (printf("Mutex initialization failed\n"), 1);
		i++;
	}
	if (pthread_mutex_init(&data->meal_mutex, NULL) != 0
		|| pthread_mutex_init(&data->print_mutex, NULL) != 0
		|| pthread_mutex_init(&data->data_mutex, NULL) != 0)
		return (printf("Mutex initialization failed\n"), 1);
	return (0);
}

void	in_forks(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_philo)
	{
		data->philos[i].left_fork = i;
		data->philos[i].right_fork = (i + 1) % data->num_philo;
		i++;
	}
}

int	in_sim(t_data *data, int ac, char **av)
{
	data->num_philo = ft_atoi(av[1]);
	data->time_to_sleep = ft_atoi(av[4]);
	data->time_to_eat = ft_atoi(av[3]);
	data->time_to_die = ft_atoi(av[2]);
	if (ac == 6)
		data->nb_meals = ft_atoi(av[5]);
	else
		data->nb_meals = -1;
	if (data->num_philo < 1 || data->num_philo > 200)
		return (printf(NUM), 1);
	if (data->time_to_die < 1 || data->time_to_eat < 1
		|| data->time_to_sleep < 1)
		return (printf(LG), 1);
	if (ac == 6 && data->nb_meals < 1)
		return (printf(LG), 1);
	data->start_time = curr_time();
	data->sim_run = 1;
	return (0);
}

int	in_philo(t_data *data)
{
	if (in_mutex(data) == 1)
		return (1);
	if (in_philos(data) == 1)
		return (1);
	in_forks(data);
	return (0);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac < 5 || ac > 6)
		return (printf(NOT_VALID), 1);
	memset(&data, 0, sizeof(t_data));
	if (check_args(ac, av) == 1)
		return (1);
	if (in_sim(&data, ac, av) == 1)
		return (1);
	if (in_philo(&data) == 1)
		return (destroy_mutex(&data), ft_free(&data), 1);
	if (start_sim(&data) == 1)
		return (destroy_mutex(&data), ft_free(&data), 1);
	return (destroy_mutex(&data), ft_free(&data), 0);
}
