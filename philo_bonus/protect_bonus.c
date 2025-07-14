/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   protect_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:12:07 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/11 11:12:09 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

int	in_philos(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo) * data->num_philo);
	if (!data->philos)
		return (printf("Memory allocation failed\n"), 1);
	i = 0;
	while (i < data->num_philo)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_eat_time = curr_time();
		data->philos[i].start_time = data->start_time;
		data->philos[i].data = data;
		data->philos[i].pid = 0;
		i++;
	}
	return (0);
}

void	cleanup_semaphores(t_data *data)
{
	if (data->forks)
	{
		sem_close(data->forks);
		sem_unlink("/philo_forks");
	}
	if (data->print_sem)
	{
		sem_close(data->print_sem);
		sem_unlink("/philo_print");
	}
	if (data->meal_sem)
	{
		sem_close(data->meal_sem);
		sem_unlink("/philo_meal");
	}
	if (data->sim_sem)
	{
		sem_close(data->sim_sem);
		sem_unlink("/philo_sim");
	}
}

// void	ft_free(t_data *data)
// {
// 	if (data->pids)
// 		free(data->pids);
// 	if (data->philos)
// 		free(data->philos);
// }

void ft_free(t_data *data)
{
    if (data)
    {
        if (data->pids)
            free(data->pids);
        if (data->philos)
            free(data->philos);
        data->pids = NULL;
        data->philos = NULL;
    }
}