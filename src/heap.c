/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

static int	precedes(t_coder *a, t_coder *b)
{
	if (a->sim->config.scheduler == POLICY_EDF
		&& a->request_deadline != b->request_deadline)
		return (a->request_deadline < b->request_deadline);
	if (a->request_order != b->request_order)
		return (a->request_order < b->request_order);
	return (a->id < b->id);
}

static void	swap(t_coder **a, t_coder **b)
{
	t_coder	*temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

void	heap_push(t_dongle *dongle, t_coder *coder)
{
	int	i;
	int	parent;

	i = dongle->heap_size;
	dongle->heap[i] = coder;
	dongle->heap_size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!precedes(dongle->heap[i], dongle->heap[parent]))
			break ;
		swap(&dongle->heap[i], &dongle->heap[parent]);
		i = parent;
	}
}

void	heap_pop(t_dongle *dongle)
{
	int	i;
	int	child;

	if (dongle->heap_size == 0)
		return ;
	dongle->heap_size--;
	dongle->heap[0] = dongle->heap[dongle->heap_size];
	dongle->heap[dongle->heap_size] = NULL;
	i = 0;
	while (2 * i + 1 < dongle->heap_size)
	{
		child = 2 * i + 1;
		if (child + 1 < dongle->heap_size
			&& precedes(dongle->heap[child + 1], dongle->heap[child]))
			child++;
		if (!precedes(dongle->heap[child], dongle->heap[i]))
			break ;
		swap(&dongle->heap[child], &dongle->heap[i]);
		i = child;
	}
}
