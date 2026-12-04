#include "../includes/codexion.h"
#include <stdio.h>

static void increment_counter(t_coder *coder)
{
    int i;

    i = 0;
    while (i < 10000)
    {
        pthread_mutex_lock(&coder->sim->state_mutex);
        coder->sim->shared_counter++;
        pthread_mutex_unlock(&coder->sim->state_mutex);
        i++;
    }
}  

static void *coder_routine(void *arg)
{
    t_coder *coder;

    coder = (t_coder *)arg;
    increment_counter(coder);
    return (NULL);
    // coder = (t_coder *)arg;
    // pthread_mutex_lock(&coder->sim->print_mutex);
    // printf("%lld %d started\n",
    //     get_time_ms() - coder->sim->start_time,
    //     coder->id);
    // pthread_mutex_unlock(&coder->sim->print_mutex);
    // precise_sleep(200);
    // return (NULL);
}

int start_threads(t_sim *sim)
{
    int i;

    i = 0;
    while (i < sim->config.coder_count)
    {
        if (pthread_create(&sim->coders[i].thread, NULL,
                coder_routine, &sim->coders[i]) != 0)
            return (1);
        sim->threads_created++;
        i++;
    }
    return (0);
}


void join_threads(t_sim *sim)
{
    int i;

    i = 0;
    while (i < sim->threads_created)
    {
        pthread_join(sim->coders[i].thread, NULL);
        i++;
    }
}
