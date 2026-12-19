/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"
#include <sys/time.h>
#include <time.h>
#include <errno.h>

long long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	wait_event(t_sim *sim, long long deadline)
{
	struct timespec	ts;
	int				error;

	if (deadline < 0)
		error = pthread_cond_wait(&sim->event, &sim->state_mutex);
	else
	{
		ts.tv_sec = deadline / 1000;
		ts.tv_nsec = (deadline % 1000) * 1000000;
		error = pthread_cond_timedwait(&sim->event, &sim->state_mutex, &ts);
	}
	if (error != 0 && error != ETIMEDOUT)
	{
		sim->failed = 1;
		stop_locked(sim);
	}
}

int	wait_phase(t_sim *sim, long long duration_ms)
{
	long long	deadline;
	int			completed;

	pthread_mutex_lock(&sim->state_mutex);
	deadline = get_time_ms() + duration_ms;
	while (!sim->stopped && get_time_ms() < deadline)
		wait_event(sim, deadline);
	completed = !sim->stopped;
	pthread_mutex_unlock(&sim->state_mutex);
	return (completed);
}
