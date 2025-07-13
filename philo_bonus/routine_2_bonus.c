/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_2_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:12:15 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/11 11:12:18 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "philo_bonus.h"

// void	*death_monitor(void *arg)
// {
// 	t_philo	*philo;

// 	philo = (t_philo *)arg;
// 	while (is_sim_run(philo->data))
// 	{
// 		if (check_death(philo) == 1)
// 		{
// 			print_status(philo, "died");
// 			end_sim(philo->data);
// 			exit(1);
// 		}
// 		usleep(1000);
// 	}
// 	return (NULL);
// }

// int	check_death(t_philo *philo)
// {
// 	long long	now;
// 	long long	last_time;

// 	now = curr_time();
// 	sem_wait(philo->data->meal_sem);
// 	last_time = now - philo->last_eat_time;
// 	sem_post(philo->data->meal_sem);
// 	if (last_time >= philo->data->time_to_die)
// 		return (1);
// 	return (0);
// }

// void	end_sim(t_data *data)
// {
// 	sem_wait(data->sim_sem);
// 	data->sim_run = 0;
// 	sem_post(data->sim_sem);
// }

#include "philo_bonus.h"

void	*death_monitor(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	while (is_sim_run(philo->data))
	{
		if (check_death(philo) == 1)
		{
			print_status(philo, "died");
			end_sim(philo->data);
			exit(1);
		}
		usleep(1000);
	}
	return (NULL);
}

int	check_death(t_philo *philo)
{
	long long	now;
	long long	last_time;
	int			meals_count;

	now = curr_time();
	sem_wait(philo->data->meal_sem);
	last_time = philo->last_eat_time;
	meals_count = philo->meals_eaten;
	sem_post(philo->data->meal_sem);
	
	// If philosopher has eaten enough meals, don't check for death
	if (philo->data->nb_meals > 0 && meals_count >= philo->data->nb_meals)
		return (0);
	
	if (now - last_time >= philo->data->time_to_die)
		return (1);
	return (0);
}

void	end_sim(t_data *data)
{
	sem_wait(data->sim_sem);
	data->sim_run = 0;
	sem_post(data->sim_sem);
}