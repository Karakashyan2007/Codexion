/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   state.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"
#include <stdio.h>

int	wait_for_start(t_sim *sim)
{
	int	started;

	pthread_mutex_lock(&sim->state_mutex);
	while (!sim->started && !sim->stopped)
		wait_event(sim, -1);
	started = !sim->stopped;
	pthread_mutex_unlock(&sim->state_mutex);
	return (started);
}

void	stop_locked(t_sim *sim)
{
	sim->stopped = 1;
	pthread_cond_broadcast(&sim->event);
}

int	is_expired(t_coder *coder, long long now)
{
	return (now - coder->last_compile_start >= coder->sim->config.burnout_ms);
}

t_coder	*expired_coder(t_sim *sim, long long now)
{
	t_coder	*expired;
	int		i;

	expired = NULL;
	i = 0;
	while (i < sim->config.coder_count)
	{
		if (is_expired(&sim->coders[i], now)
			&& (!expired || sim->coders[i].last_compile_start
				< expired->last_compile_start))
			expired = &sim->coders[i];
		i++;
	}
	return (expired);
}

void	log_state(t_coder *coder, char *message, long long now)
{
	t_sim	*sim;

	sim = coder->sim;
	if (sim->stopped)
		return ;
	pthread_mutex_lock(&sim->print_mutex);
	printf("%lld %d %s\n", now - sim->start_time, coder->id, message);
	pthread_mutex_unlock(&sim->print_mutex);
}
