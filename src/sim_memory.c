#include "../includes/codexion.h"
#include <stdlib.h>

static void link_coders(t_sim *sim)
{
    int i;
    int count;

    i = 0;
    count = sim->config.coder_count;
    while (i < count)
    {
        sim->dongles[i].id = i + 1;
        sim->coders[i].id = i + 1;
        sim->coders[i].sim = sim;
        sim->coders[i].left_dongle = &sim->dongles[i];
        sim->coders[i].right_dongle = &sim->dongles[(i + 1) % count];
        sim->coders[i].compile_count = 0;
        sim->coders[i].last_compile_start = 0;
        sim->dongles[i].in_use = 0;
        sim->dongles[i].cooldown_until = 0;
        i++;
    }
}

static int init_mutexes(t_sim *sim)
{
    int i;

    i = 0;
    while (i < sim->config.coder_count)
    {
        if (pthread_mutex_init(&sim->dongles[i].mutex,
                NULL) != 0)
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
    return (1);
}

int init_arrays(t_sim *sim)
{
    int count;

    count = sim->config.coder_count;
    sim->coders = malloc(sizeof(t_coder) * count);
    if (!sim->coders)
    {
        return(0);
    }
    sim->dongles = malloc(sizeof(t_dongle) * count);
    if(!sim->dongles)
    {
        free(sim->coders);
        sim->coders = NULL;
        return(0);
    }
    link_coders(sim);
    return(init_mutexes(sim));
}

static void cleanup_mutexes(t_sim *sim)
{
    if (sim->state_mutex_ready)
    {
        pthread_mutex_destroy(&sim->state_mutex);
        sim->state_mutex_ready = 0;
    }
    if (sim->print_mutex_ready)
    {
        pthread_mutex_destroy(&sim->print_mutex);
        sim->print_mutex_ready = 0;
    }
    while (sim->dongle_mutexes_ready > 0)
    {
        sim->dongle_mutexes_ready--;
        pthread_mutex_destroy(
            &sim->dongles[sim->dongle_mutexes_ready].mutex);
    }
}

void cleanup_arrays(t_sim *sim)
{
    cleanup_mutexes(sim);
    free(sim->coders);
    free(sim->dongles);
    sim->coders = NULL;
    sim->dongles = NULL;
}