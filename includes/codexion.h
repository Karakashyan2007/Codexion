/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akarakas <akarakas@student.42.fr>       +   #+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 17:50:00 by akarakas          #+#    #+#             */
/*   Updated: 2026/12/19 17:50:00 by akarakas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>

typedef enum e_scheduler
{
	POLICY_FIFO,
	POLICY_EDF
}	t_scheduler;

typedef struct s_config
{
	int			coder_count;
	long long	burnout_ms;
	long long	compile_ms;
	long long	debug_ms;
	long long	refactor_ms;
	int			required_compiles;
	long long	dongle_cooldown_ms;
	t_scheduler	scheduler;
}	t_config;

typedef struct s_sim			t_sim;
typedef struct s_coder			t_coder;

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	mutex;
	int				in_use;
	long long		cooldown_until;
	t_coder			*heap[2];
	int				heap_size;
}	t_dongle;

struct s_coder
{
	int					id;
	t_dongle			*left_dongle;
	t_dongle			*right_dongle;
	t_sim				*sim;
	pthread_t			thread;
	long long			last_compile_start;
	int					compile_count;
	int					request_pending;
	long long			request_deadline;
	unsigned long long	request_order;
};

struct s_sim
{
	t_config			config;
	t_coder				*coders;
	t_dongle			*dongles;
	int					dongle_mutexes_ready;
	pthread_mutex_t		print_mutex;
	pthread_mutex_t		state_mutex;
	pthread_cond_t		event;
	int					print_mutex_ready;
	int					state_mutex_ready;
	int					event_ready;
	int					started;
	int					stopped;
	int					failed;
	int					finished_count;
	long long			start_time;
	unsigned long long	next_order;
	int					threads_created;
	pthread_t			monitor;
	int					monitor_created;
};

int			parse_config(t_config *config, char **argv);
int			init_arrays(t_sim *sim);
int			init_mutexes(t_sim *sim);
void		cleanup_arrays(t_sim *sim);
int			start_threads(t_sim *sim);
int			join_threads(t_sim *sim);
void		*coder_routine(void *arg);
void		*monitor_routine(void *arg);
long long	get_time_ms(void);
int			wait_phase(t_sim *sim, long long duration_ms);
void		wait_event(t_sim *sim, long long deadline);
int			wait_for_start(t_sim *sim);
void		stop_locked(t_sim *sim);
int			is_expired(t_coder *coder, long long now);
t_coder		*expired_coder(t_sim *sim, long long now);
void		log_state(t_coder *coder, char *message, long long now);
void		lock_pair(t_coder *coder);
void		unlock_pair(t_coder *coder);
void		heap_push(t_dongle *dongle, t_coder *coder);
void		heap_pop(t_dongle *dongle);
void		register_request(t_coder *coder);
void		queue_initial_requests(t_sim *sim);
int			wait_for_pair(t_coder *coder);
int			try_reserve_pair(t_coder *coder);
long long	release_pair(t_coder *coder);
void		single_coder(t_coder *coder);
int			finish_compile(t_coder *coder, int completed);
int			start_refactor(t_coder *coder);

#endif
