/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"
#include <string.h>
#include <unistd.h>

static int	error_message(char *message)
{
	write(2, message, strlen(message));
	return (1);
}

int	main(int argc, char **argv)
{
	t_sim	sim;
	int		error;

	memset(&sim, 0, sizeof(sim));
	if (argc != 9 || parse_config(&sim.config, argv) != 0)
		return (error_message("Error: invalid arguments\n"));
	if (!init_arrays(&sim))
	{
		cleanup_arrays(&sim);
		return (error_message("Error: initialization failed\n"));
	}
	error = start_threads(&sim);
	if (join_threads(&sim))
		return (error_message("Error: thread join failed\n"));
	if (sim.failed)
		error = 1;
	cleanup_arrays(&sim);
	if (error)
		return (error_message("Error: thread operation failed\n"));
	return (0);
}
