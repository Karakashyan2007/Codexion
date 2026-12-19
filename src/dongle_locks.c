/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_locks.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/codexion.h"

void	lock_pair(t_coder *coder)
{
	t_dongle	*l;
	t_dongle	*r;

	l = coder->left_dongle;
	r = coder->right_dongle;
	if (l->id < r->id)
	{
		pthread_mutex_lock(&l->mutex);
		pthread_mutex_lock(&r->mutex);
	}
	else
	{
		pthread_mutex_lock(&r->mutex);
		if (l != r)
			pthread_mutex_lock(&l->mutex);
	}
}

void	unlock_pair(t_coder *coder)
{
	t_dongle	*l;
	t_dongle	*r;

	l = coder->left_dongle;
	r = coder->right_dongle;
	if (l->id < r->id)
	{
		pthread_mutex_unlock(&r->mutex);
		pthread_mutex_unlock(&l->mutex);
	}
	else
	{
		if (l != r)
			pthread_mutex_unlock(&l->mutex);
		pthread_mutex_unlock(&r->mutex);
	}
}
