/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_1_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:12:11 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/15 10:21:42 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	print_status(t_philo *philo, char *str)
{
	long long	time;

	sem_wait(philo->data->print_sem);
	if (is_sim_run(philo->data) || ft_strcmp(str, "died") == 0)
	{
		time = curr_time() - philo->data->start_time;
		printf("%lld ", time);
		printf("%d ", philo->id);
		printf("%s\n", str);
	}
	if (ft_strcmp(str, "died") != 0)
		sem_post(philo->data->print_sem);
}

int	start_sim(t_data *data, int i, int status, int end_philo)
{
	while (i < data->num_philo)
	{
		data->pids[i] = fork();
		if (data->pids[i] == -1)
			return (printf("Fork failed\n"), 1);
		if (data->pids[i] == 0)
		{
			life_philo(&data->philos[i]);
			exit(0);
		}
		i++;
	}
	while (waitpid(-1, &status, 0) > 0)
	{
		if (WIFEXITED(status) && WEXITSTATUS(status) == 1)
			break;
		end_philo++;
		if (data->nb_meals != -1 && end_philo == data->num_philo)
			break;
	}
	i = -1;
    while (++i < data->num_philo)
        if (data->pids[i] > 0)
			(1) && kill(data->pids[i], SIGKILL), waitpid(data->pids[i], NULL, 0);
    return (cleanup_semaphores(data), ft_free(data), 0);
}

static void	handle_single_philo(t_philo *philo)
{
	sem_wait(philo->data->forks);
	print_status(philo, "has taken a fork");
	while (is_sim_run(philo->data))
		usleep(100);
	sem_post(philo->data->forks);
	pthread_join(philo->monitor_thread, NULL);
	exit(1);
}

static int	check_meal_completion(t_philo *philo)
{
	int	meals_count;

	if (philo->data->nb_meals <= 0)
		return (0);
	sem_wait(philo->data->meal_sem);
	meals_count = philo->meals_eaten;
	sem_post(philo->data->meal_sem);
	
	return (meals_count >= philo->data->nb_meals);
}

void	life_philo(t_philo *philo)
{
	if (pthread_create(&philo->monitor_thread, NULL, death_monitor, philo) != 0)
		return (printf("Thread creation failed\n"), exit(1), (void)0);
	if (philo->data->num_philo == 1)
		return (handle_single_philo(philo));
	if (philo->id % 2 == 0)
		time_to_wait(1, philo->data);
	while (is_sim_run(philo->data))
	{
		if (take_forks(philo) == 1)
		{
			eat(philo);
			drop_forks(philo);
			if (check_meal_completion(philo))
			{
				end_sim(philo->data);
				break;
			}
			sleep_and_think(philo);
		}
		else
			break ;
	}
	pthread_join(philo->monitor_thread, NULL);
	exit(0);
}

int	is_sim_run(t_data *data)
{
	int	running;

	sem_wait(data->sim_sem);
	// running = data->sim_run;  hona
	running = 1;
	sem_post(data->sim_sem);
	return (running);
}
