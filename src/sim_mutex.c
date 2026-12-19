/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_mutex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

int	init_mutexes(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->config.coder_count)
	{
		if (pthread_mutex_init(&sim->dongles[i].mutex, NULL) != 0)
			return (0);
		sim->dongle_mutexes_ready++;
		i++;
	}
	if (pthread_mutex_init(&sim->print_mutex, NULL) != 0)
		return (0);
	sim->print_mutex_ready = 1;
	if (pthread_mutex_init(&sim->state_mutex, NULL) != 0)
		return (0);
	sim->state_mutex_ready = 1;
	if (pthread_cond_init(&sim->event, NULL) != 0)
		return (0);
	sim->event_ready = 1;
	return (1);
}
