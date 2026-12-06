#include "../includes/codexion.h"
#include <stdio.h>

int reserve_dongle(t_dongle *dongle);

void    init_cd()
{
    t_sim mil = {0};
    int i;

    i = 0;
    mil.config.coder_count = 4;
    mil.config.dongle_cooldown_ms = 500;
    if(!init_arrays(&mil))
    {
        cleanup_arrays(&mil);
        return;
    }
    while (mil.config.coder_count > i)
    {
        printf("Coder %d: left %d, right %d\n", mil.coders[i].id,mil.coders[i].left_dongle->id,mil.coders[i].right_dongle->id);
        i++;
    }
    printf("Coder 1: %d\n", try_reserve_pair(&mil.coders[0]));
    release_pair(&mil.coders[0]);
    printf("Coder 1 during cooldown: %d\n", try_reserve_pair(&mil.coders[0]));
    precise_sleep(550);
    printf("Coder 1 after cooldown: %d\n", try_reserve_pair(&mil.coders[0]));
    cleanup_arrays(&mil);
}

int reserve_dongle(t_dongle *dongle)
{
    pthread_mutex_lock(&dongle->mutex);
    if (dongle->in_use)
    {
        pthread_mutex_unlock(&dongle->mutex);
        return (0);
    }    
    dongle->in_use = 1;
    pthread_mutex_unlock(&dongle->mutex);
    return(1);
}

int main(void)
{
    init_cd();
    return (0);
}