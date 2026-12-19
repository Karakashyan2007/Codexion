/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

void	register_request(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	coder->request_pending = 1;
	coder->request_order = sim->next_order++;
	coder->request_deadline = coder->last_compile_start
		+ sim->config.burnout_ms;
	lock_pair(coder);
	heap_push(coder->left_dongle, coder);
	heap_push(coder->right_dongle, coder);
	unlock_pair(coder);
}

static long long	cooldown_deadline(t_coder *coder)
{
	t_dongle	*l;
	t_dongle	*r;
	long long	wakeup;

	l = coder->left_dongle;
	r = coder->right_dongle;
	wakeup = -1;
	lock_pair(coder);
	if (!l->in_use && !r->in_use && l->heap_size && r->heap_size
		&& l->heap[0] == coder && r->heap[0] == coder)
	{
		wakeup = l->cooldown_until;
		if (r->cooldown_until > wakeup)
			wakeup = r->cooldown_until;
		if (is_expired(coder, get_time_ms()))
			wakeup = -1;
	}
	unlock_pair(coder);
	return (wakeup);
}

int	wait_for_pair(t_coder *coder)
{
	t_sim	*sim;
	int		granted;

	sim = coder->sim;
	granted = 0;
	pthread_mutex_lock(&sim->state_mutex);
	if (!sim->stopped && !coder->request_pending)
		register_request(coder);
	while (!sim->stopped)
	{
		if (try_reserve_pair(coder))
		{
			granted = 1;
			break ;
		}
		wait_event(sim, cooldown_deadline(coder));
	}
	pthread_mutex_unlock(&sim->state_mutex);
	return (granted);
}

void	queue_initial_requests(t_sim *sim)
{
	int	i;

	if (sim->config.coder_count == 1)
		return ;
	i = 0;
	while (i < sim->config.coder_count)
	{
		register_request(&sim->coders[i]);
		i += 2;
	}
	i = 1;
	while (i < sim->config.coder_count)
	{
		register_request(&sim->coders[i]);
		i += 2;
	}
}
