/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_3_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:12:20 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/11 12:13:02 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "philo_bonus.h"

// void	sleep_and_think(t_philo *philo)
// {
// 	if (!is_sim_run(philo->data))
// 		return ;
// 	print_status(philo, "is sleeping");
// 	time_to_wait(philo->data->time_to_sleep, philo->data);
// 	if (!is_sim_run(philo->data))
// 		return ;
// 	print_status(philo, "is thinking");
// 	if (philo->data->num_philo % 2 == 1)
// 		time_to_wait(1, philo->data);
// }

// int	take_forks(t_philo *philo)
// {
// 	if (!is_sim_run(philo->data))
// 		return (0);
// 	sem_wait(philo->data->forks);
// 	if (!is_sim_run(philo->data))
// 	{
// 		sem_post(philo->data->forks);
// 		return (0);
// 	}
// 	print_status(philo, "has taken a fork");
// 	sem_wait(philo->data->forks);
// 	if (!is_sim_run(philo->data))
// 	{
// 		sem_post(philo->data->forks);
// 		sem_post(philo->data->forks);
// 		return (0);
// 	}
// 	print_status(philo, "has taken a fork");
// 	return (1);
// }

// void	eat(t_philo *philo)
// {
// 	if (!is_sim_run(philo->data))
// 		return ;
// 	sem_wait(philo->data->meal_sem);
// 	philo->last_eat_time = curr_time();
// 	philo->meals_eaten++;
// 	sem_post(philo->data->meal_sem);
// 	print_status(philo, "is eating");
// 	time_to_wait(philo->data->time_to_eat, philo->data);
// }

// void	drop_forks(t_philo *philo)
// {
// 	sem_post(philo->data->forks);
// 	sem_post(philo->data->forks);
// }

#include "philo_bonus.h"

void	sleep_and_think(t_philo *philo)
{
	if (!is_sim_run(philo->data))
		return ;
	print_status(philo, "is sleeping");
	time_to_wait(philo->data->time_to_sleep, philo->data);
	if (!is_sim_run(philo->data))
		return ;
	print_status(philo, "is thinking");
	if (philo->data->num_philo % 2 == 1)
		time_to_wait(1, philo->data);
}

int	take_forks(t_philo *philo)
{
	if (!is_sim_run(philo->data))
		return (0);
	sem_wait(philo->data->forks);
	if (!is_sim_run(philo->data))
	{
		sem_post(philo->data->forks);
		return (0);
	}
	print_status(philo, "has taken a fork");
	sem_wait(philo->data->forks);
	if (!is_sim_run(philo->data))
	{
		sem_post(philo->data->forks);
		sem_post(philo->data->forks);
		return (0);
	}
	print_status(philo, "has taken a fork");
	return (1);
}

void	eat(t_philo *philo)
{
	if (!is_sim_run(philo->data))
		return ;
	
	print_status(philo, "is eating");
	
	// Critical section: update both last_eat_time and meals_eaten atomically
	sem_wait(philo->data->meal_sem);
	philo->last_eat_time = curr_time();
	philo->meals_eaten++;
	sem_post(philo->data->meal_sem);
	
	time_to_wait(philo->data->time_to_eat, philo->data);
}

void	drop_forks(t_philo *philo)
{
	sem_post(philo->data->forks);
	sem_post(philo->data->forks);
}