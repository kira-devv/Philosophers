/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:11:41 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/15 10:19:58 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

int	in_semaphores(t_data *data)
{
	sem_unlink("/philo_forks");
	sem_unlink("/philo_print");
	sem_unlink("/philo_meal");
	sem_unlink("/philo_sim");
	data->forks = sem_open("/philo_forks", O_CREAT | O_EXCL, 0644,
			data->num_philo);
	if (data->forks == SEM_FAILED)
		return (printf("Semaphore creation failed\n"), 1);
	data->print_sem = sem_open("/philo_print", O_CREAT | O_EXCL, 0644, 1);
	if (data->print_sem == SEM_FAILED)
		return (printf("Semaphore creation failed\n"), 1);
	data->meal_sem = sem_open("/philo_meal", O_CREAT | O_EXCL, 0644, 1);
	if (data->meal_sem == SEM_FAILED)
		return (printf("Semaphore creation failed\n"), 1);
	data->sim_sem = sem_open("/philo_sim", O_CREAT | O_EXCL, 0644, 1);
	if (data->sim_sem == SEM_FAILED)
		return (printf("Semaphore creation failed\n"), 1);
	return (0);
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
	data->sim_run = 1;
	data->start_time = curr_time();
	return (0);
}

int	in_philo(t_data *data)
{
	if (in_semaphores(data) == 1)
		return (1);
	if (in_philos(data) == 1)
		return (1);
	data->pids = malloc(sizeof(pid_t) * data->num_philo);
	if (!data->pids)
		return (printf("Memory allocation failed\n"), 1);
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
		return (cleanup_semaphores(&data), ft_free(&data), 1);
	if (start_sim(&data, 0, 0, 0) == 1)
		return (cleanup_semaphores(&data), ft_free(&data), 1);
	return (cleanup_semaphores(&data), ft_free(&data), 0);
}
