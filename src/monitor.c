/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

static long long	next_deadline(t_sim *sim)
{
	long long	deadline;
	long long	current;
	int			i;

	deadline = sim->coders[0].last_compile_start + sim->config.burnout_ms;
	i = 1;
	while (i < sim->config.coder_count)
	{
		current = sim->coders[i].last_compile_start + sim->config.burnout_ms;
		if (current < deadline)
			deadline = current;
		i++;
	}
	return (deadline);
}

void	*monitor_routine(void *arg)
{
	t_sim		*sim;
	t_coder		*expired;
	long long	now;

	sim = arg;
	if (!wait_for_start(sim))
		return (NULL);
	pthread_mutex_lock(&sim->state_mutex);
	while (!sim->stopped)
	{
		now = get_time_ms();
		expired = expired_coder(sim, now);
		if (expired)
		{
			log_state(expired, "burned out", now);
			stop_locked(sim);
		}
		else
			wait_event(sim, next_deadline(sim));
	}
	pthread_mutex_unlock(&sim->state_mutex);
	return (NULL);
}
