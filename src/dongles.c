/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

static int	dongle_available(t_dongle *dongle, t_coder *coder,
		long long now)
{
	return (!dongle->in_use && now >= dongle->cooldown_until
		&& dongle->heap_size > 0 && dongle->heap[0] == coder);
}

static void	grant_pair(t_coder *coder, long long now)
{
	coder->left_dongle->in_use = 1;
	coder->right_dongle->in_use = 1;
	heap_pop(coder->left_dongle);
	heap_pop(coder->right_dongle);
	coder->last_compile_start = now;
	coder->request_pending = 0;
}

int	try_reserve_pair(t_coder *coder)
{
	long long	now;
	int			success;

	lock_pair(coder);
	now = get_time_ms();
	success = !is_expired(coder, now)
		&& coder->left_dongle != coder->right_dongle
		&& dongle_available(coder->left_dongle, coder, now)
		&& dongle_available(coder->right_dongle, coder, now);
	if (success)
		grant_pair(coder, now);
	unlock_pair(coder);
	if (success)
	{
		log_state(coder, "has taken a dongle", now);
		log_state(coder, "has taken a dongle", now);
		log_state(coder, "is compiling", now);
		pthread_cond_broadcast(&coder->sim->event);
	}
	return (success);
}

long long	release_pair(t_coder *coder)
{
	long long	now;
	long long	until;

	lock_pair(coder);
	now = get_time_ms();
	until = now + coder->sim->config.dongle_cooldown_ms;
	coder->left_dongle->in_use = 0;
	coder->right_dongle->in_use = 0;
	coder->left_dongle->cooldown_until = until;
	coder->right_dongle->cooldown_until = until;
	unlock_pair(coder);
	pthread_cond_broadcast(&coder->sim->event);
	return (now);
}
