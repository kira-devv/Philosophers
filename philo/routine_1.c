/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:11:06 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/11 11:11:08 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_status(t_philo *philo, char *str)
{
	long long	time;

	pthread_mutex_lock(&philo->data->print_mutex);
	if (is_sim_run(philo->data) || ft_strcmp(str, "died") == 0)
	{
		time = curr_time() - philo->data->start_time;
		printf("%lld ", time);
		printf("%d ", philo->id);
		printf("%s\n", str);
	}
	pthread_mutex_unlock(&philo->data->print_mutex);
}

int	start_sim(t_data *data)
{
	int	i;

	if (pthread_create(&data->monitor, NULL, death_monitor, data) != 0)
		return (printf("Thread creation failed\n"), 1);
	i = -1;
	while (++i < data->num_philo)
		if (pthread_create(&data->philos[i].thread_id, NULL,
				life_philo, &data->philos[i]) != 0)
			return (printf("Thread creation failed\n"), 1);
	i = -1;
	while (++i < data->num_philo)
		if (pthread_join(data->philos[i].thread_id, NULL) != 0)
			return (printf("Thread join failed\n"), 1);
	if (pthread_join(data->monitor, NULL) != 0)
		return (printf("Thread join failed\n"), 1);
	return (0);
}

void	*life_philo(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->data->num_philo == 1)
		return (pthread_mutex_lock(&philo->data->forks[philo->left_fork]),
			print_status(philo, "has taken a fork"),
			time_to_wait(philo->data->time_to_die, philo->data),
			pthread_mutex_unlock(&philo->data->forks[philo->left_fork]),
			NULL);
	if (philo->id % 2 == 0)
		time_to_wait(1, philo->data);
	while (is_sim_run(philo->data))
	{
		if (take_forks(philo, 0, 0) == 1)
		{
			eat(philo);
			drop_forks(philo);
			sleep_and_think(philo);
		}
		else
			break ;
	}
	return (NULL);
}

int	is_sim_run(t_data *data)
{
	int	running;

	pthread_mutex_lock(&data->data_mutex);
	running = data->sim_run;
	pthread_mutex_unlock(&data->data_mutex);
	return (running);
}
