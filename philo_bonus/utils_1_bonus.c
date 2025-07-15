/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahalaoui <ahalaoui@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 11:12:24 by ahalaoui          #+#    #+#             */
/*   Updated: 2025/07/15 10:15:43 by ahalaoui         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

long long	curr_time(void)
{
	struct timeval	t_v;

	gettimeofday(&t_v, NULL);
	return ((t_v.tv_sec * 1000) + (t_v.tv_usec / 1000));
}

void	time_to_wait(long long duration_ms, t_data *data)
{
	long long	start;

	start = curr_time();
	while ((curr_time() - start) < duration_ms)
	{
		if (!is_sim_run(data))
			return ;
		usleep(500);
	}
}

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	if (!s1 || !s2)
		return (0);
	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return (s1[i] - s2[i]);
}

int	check_args(int ac, char **av)
{
	int	i;
	int	j;

	i = 1;
	while (i < ac && av[i] != NULL)
	{
		j = 0;
		if (av[i][0] == '-')
			return (printf(NEG), 1);
		if (av[i][0] == '+')
		{
			if (av[i][1] == '\0')
				return (printf(CHECK_NUM), 1);
			j++;
		}
		while (av[i][j])
		{
			if (av[i][j] < '0' || av[i][j] > '9')
				return (printf(CHECK_NUM), 1);
			j++;
		}
		i++;
	}
	return (0);
}

long	ft_atoi(char *str)
{
	int		i;
	int		signe;
	long	res;
	long	checker;

	i = 0;
	signe = 1;
	res = 0;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+')
		i++;
	while (str[i] >= '0' && str[i] <= '9')
	{
		checker = res;
		res = (str[i] - '0') + (res * 10);
		if (res / 10 != checker && signe < 0)
			return (0);
		else if (res / 10 != checker && signe >= 0)
			return (-1);
		i++;
	}
	return (res * signe);
}
