/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

static void	begin_simulation(t_sim *sim)
{
	int	i;

	pthread_mutex_lock(&sim->state_mutex);
	sim->start_time = get_time_ms();
	i = 0;
	while (i < sim->config.coder_count)
	{
		sim->coders[i].last_compile_start = sim->start_time;
		i++;
	}
	queue_initial_requests(sim);
	sim->started = 1;
	pthread_cond_broadcast(&sim->event);
	pthread_mutex_unlock(&sim->state_mutex);
}

static int	start_failed(t_sim *sim)
{
	pthread_mutex_lock(&sim->state_mutex);
	sim->failed = 1;
	stop_locked(sim);
	pthread_mutex_unlock(&sim->state_mutex);
	return (1);
}

int	start_threads(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.coder_count)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
			return (start_failed(sim));
		sim->threads_created++;
		i++;
	}
	if (pthread_create(&sim->monitor, NULL, monitor_routine, sim) != 0)
		return (start_failed(sim));
	sim->monitor_created = 1;
	begin_simulation(sim);
	return (0);
}

int	join_threads(t_sim *sim)
{
	int	i;
	int	error;

	i = 0;
	error = 0;
	while (i < sim->threads_created)
	{
		if (pthread_join(sim->coders[i].thread, NULL) != 0)
			error = 1;
		i++;
	}
	if (sim->monitor_created && pthread_join(sim->monitor, NULL) != 0)
		error = 1;
	return (error);
}
