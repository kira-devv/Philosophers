/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:11:15 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/11 11:11:18 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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

int	take_forks(t_philo *philo, int fork_1, int fork_2)
{
	if (!is_sim_run(philo->data))
		return (0);
	if (philo->left_fork < philo->right_fork)
	{
		fork_1 = philo->left_fork;
		fork_2 = philo->right_fork;
	}
	else
	{
		fork_1 = philo->right_fork;
		fork_2 = philo->left_fork;
	}
	pthread_mutex_lock(&philo->data->forks[fork_1]);
	if (!is_sim_run(philo->data))
		return (pthread_mutex_unlock(&philo->data->forks[fork_1]), 0);
	print_status(philo, "has taken a fork");
	pthread_mutex_lock(&philo->data->forks[fork_2]);
	if (!is_sim_run(philo->data))
		return (pthread_mutex_unlock(&philo->data->forks[fork_2]),
			pthread_mutex_unlock(&philo->data->forks[fork_1]), 0);
	return (print_status(philo, "has taken a fork"), 1);
}

void	eat(t_philo *philo)
{
	if (!is_sim_run(philo->data))
		return ;
	pthread_mutex_lock(&philo->data->meal_mutex);
	philo->last_eat_time = curr_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->meal_mutex);
	print_status(philo, "is eating");
	time_to_wait(philo->data->time_to_eat, philo->data);
}

void	drop_forks(t_philo *philo)
{
	pthread_mutex_unlock(&philo->data->forks[philo->left_fork]);
	pthread_mutex_unlock(&philo->data->forks[philo->right_fork]);
}
