#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>

typedef enum e_scheduler
{
    POLICY_FIFO,
    POLICY_EDF
}   t_scheduler;

typedef struct s_config
{
    int         coder_count;
    long long   burnout_ms;
    long long   compile_ms;
    long long   debug_ms;
    long long   refactor_ms;
    int         required_compiles;
    long long   dongle_cooldown_ms;
    t_scheduler scheduler;
}   t_config;

typedef struct s_sim t_sim;

typedef struct s_dongle
{
    int id;
    pthread_mutex_t mutex;
    int             in_use;
    long long       cooldown_until;
}   t_dongle;

typedef struct s_coder
{
    int         id;
    t_dongle    *left_dongle;
    t_dongle    *right_dongle;
    t_sim       *sim;
    pthread_t   thread;
    long long   last_compile_start;
    int         compile_count;
}   t_coder;

struct s_sim
{
    t_config    config;
    t_coder     *coders;
    t_dongle    *dongles;
    int dongle_mutexes_ready;
    pthread_mutex_t print_mutex;
    pthread_mutex_t state_mutex;
    int             print_mutex_ready;
    int             state_mutex_ready;
    int             stopped;
    long long       start_time;
    int             threads_created;
    int shared_counter;
};

int     parse_config(t_config *config, char **argv);
void        cleanup_arrays(t_sim *sim);
int init_arrays(t_sim *sim);
int     start_threads(t_sim *sim);
void    join_threads(t_sim *sim);
long long	get_time_ms(void);
void        precise_sleep(long long duration_ms);
int         try_reserve_pair(t_coder *coder);
void        release_pair(t_coder *coder);

#endif
