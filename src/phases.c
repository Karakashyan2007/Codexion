/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   phases.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

static void	count_compile(t_coder *coder, long long now)
{
	t_sim	*sim;

	sim = coder->sim;
	if (coder->compile_count < sim->config.required_compiles)
	{
		coder->compile_count++;
		if (coder->compile_count == sim->config.required_compiles)
			sim->finished_count++;
	}
	if (sim->finished_count == sim->config.coder_count
		&& !expired_coder(sim, now))
		stop_locked(sim);
}

int	finish_compile(t_coder *coder, int completed)
{
	t_sim		*sim;
	long long	now;
	int			active;

	sim = coder->sim;
	pthread_mutex_lock(&sim->state_mutex);
	now = release_pair(coder);
	if (completed && !sim->stopped && !is_expired(coder, now))
		count_compile(coder, now);
	active = !sim->stopped && !is_expired(coder, now);
	if (active)
		log_state(coder, "is debugging", now);
	pthread_mutex_unlock(&sim->state_mutex);
	return (active);
}

int	start_refactor(t_coder *coder)
{
	t_sim		*sim;
	long long	now;
	int			active;

	sim = coder->sim;
	pthread_mutex_lock(&sim->state_mutex);
	now = get_time_ms();
	active = !sim->stopped && !is_expired(coder, now);
	if (active)
		log_state(coder, "is refactoring", now);
	pthread_mutex_unlock(&sim->state_mutex);
	return (active);
}
