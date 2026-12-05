#include "../includes/codexion.h"

static int dongle_available(t_dongle *dongle, long long now)
{
    if(dongle->in_use)
        return(0);
    if (now< dongle->cooldown_until)
        return(0);
    return(1);
}

int try_reserve_pair(t_coder *coder)
{
    t_dongle    *first;
    t_dongle    *second;
    long long   now;
    int         success;

    first = coder->left_dongle;
    second = coder->right_dongle;
    if (first->id > second->id)
    {
        first = coder->right_dongle;
        second = coder->left_dongle;
    }
    if (first == second)
        return (0);
    pthread_mutex_lock(&first->mutex);
    pthread_mutex_lock(&second->mutex);
    now = get_time_ms();
    success = dongle_available(first, now)
        && dongle_available(second, now);
    if (success)
    {
        first->in_use = 1;
        second->in_use = 1;
    }
    pthread_mutex_unlock(&second->mutex);
    pthread_mutex_unlock(&first->mutex);
    return (success);
}


void release_pair(t_coder *coder)
{
    t_dongle    *first;
    t_dongle    *second;
    long long   now;

    first = coder->left_dongle;
    second = coder->right_dongle;
    if (first->id > second->id)
    {
        first = coder->right_dongle;
        second = coder->left_dongle;
    }
    if (first == second)
        return;
    pthread_mutex_lock(&first->mutex);
    pthread_mutex_lock(&second->mutex);
    now = get_time_ms();
    first->in_use = 0;
    second->in_use = 0;
    first->cooldown_until = now
        + coder->sim->config.dongle_cooldown_ms;
    second->cooldown_until = now
        + coder->sim->config.dongle_cooldown_ms;
    pthread_mutex_unlock(&second->mutex);
    pthread_mutex_unlock(&first->mutex);
}
