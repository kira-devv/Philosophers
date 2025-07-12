/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:11:11 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/11 11:11:12 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*death_monitor(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (is_sim_run(data))
	{
		if (check_death(data, 0) == 1)
			break ;
		if (data->nb_meals > 0 && check_meals(data, 0) == 1)
		{
			end_sim(data);
			break ;
		}
		usleep(100);
	}
	return (NULL);
}

int	check_death(t_data *data, int i)
{
	long long	now;
	long long	last_time;

	now = curr_time();
	while (i < data->num_philo)
	{
		pthread_mutex_lock(&data->meal_mutex);
		last_time = now - data->philos[i].last_eat_time;
		pthread_mutex_unlock(&data->meal_mutex);
		if (last_time >= data->time_to_die)
		{
			print_status(&data->philos[i], "died");
			pthread_mutex_lock(&data->data_mutex);
			data->sim_run = 0;
			pthread_mutex_unlock(&data->data_mutex);
			return (1);
		}
		i++;
	}
	return (0);
}

int	check_meals(t_data *data, int i)
{
	int	flag;

	if (data->nb_meals <= 0)
		return (0);
	pthread_mutex_lock(&data->meal_mutex);
	flag = 1;
	while (i < data->num_philo)
	{
		if (data->philos[i].meals_eaten < data->nb_meals)
		{
			flag = 0;
			break ;
		}
		i++;
	}
	pthread_mutex_unlock(&data->meal_mutex);
	return (flag);
}

void	end_sim(t_data *data)
{
	pthread_mutex_lock(&data->data_mutex);
	data->sim_run = 0;
	pthread_mutex_unlock(&data->data_mutex);
}
