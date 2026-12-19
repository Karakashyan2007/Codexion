/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_memory.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static void	link_coders(t_sim *sim)
{
	int	i;
	int	count;

	i = 0;
	count = sim->config.coder_count;
	while (i < count)
	{
		sim->dongles[i].id = i + 1;
		sim->coders[i].id = i + 1;
		sim->coders[i].sim = sim;
		sim->coders[i].left_dongle = &sim->dongles[i];
		sim->coders[i].right_dongle = &sim->dongles[(i + 1) % count];
		i++;
	}
}

int	init_arrays(t_sim *sim)
{
	size_t	count;

	count = sim->config.coder_count;
	if (count > 100000 || count > SIZE_MAX / sizeof(t_coder)
		|| count > SIZE_MAX / sizeof(t_dongle))
		return (0);
	sim->coders = malloc(sizeof(t_coder) * count);
	if (!sim->coders)
		return (0);
	sim->dongles = malloc(sizeof(t_dongle) * count);
	if (!sim->dongles)
		return (0);
	memset(sim->coders, 0, sizeof(t_coder) * count);
	memset(sim->dongles, 0, sizeof(t_dongle) * count);
	link_coders(sim);
	return (init_mutexes(sim));
}

static void	cleanup_mutexes(t_sim *sim)
{
	if (sim->event_ready)
		pthread_cond_destroy(&sim->event);
	if (sim->state_mutex_ready)
		pthread_mutex_destroy(&sim->state_mutex);
	if (sim->print_mutex_ready)
		pthread_mutex_destroy(&sim->print_mutex);
	while (sim->dongle_mutexes_ready > 0)
	{
		sim->dongle_mutexes_ready--;
		pthread_mutex_destroy(
			&sim->dongles[sim->dongle_mutexes_ready].mutex);
	}
}

void	cleanup_arrays(t_sim *sim)
{
	cleanup_mutexes(sim);
	free(sim->coders);
	free(sim->dongles);
	sim->coders = NULL;
	sim->dongles = NULL;
}
