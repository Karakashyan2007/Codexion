/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

void	single_coder(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	pthread_mutex_lock(&sim->state_mutex);
	if (!sim->stopped && !is_expired(coder, get_time_ms()))
	{
		lock_pair(coder);
		coder->left_dongle->in_use = 1;
		unlock_pair(coder);
		log_state(coder, "has taken a dongle", get_time_ms());
	}
	while (!sim->stopped)
		wait_event(sim, -1);
	release_pair(coder);
	pthread_mutex_unlock(&sim->state_mutex);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_sim	*sim;

	coder = arg;
	sim = coder->sim;
	if (!wait_for_start(sim))
		return (NULL);
	if (sim->config.coder_count == 1)
	{
		single_coder(coder);
		return (NULL);
	}
	while (wait_for_pair(coder))
	{
		if (!finish_compile(coder, wait_phase(sim, sim->config.compile_ms)))
			break ;
		if (!wait_phase(sim, sim->config.debug_ms) || !start_refactor(coder))
			break ;
		if (!wait_phase(sim, sim->config.refactor_ms))
			break ;
	}
	return (NULL);
}
