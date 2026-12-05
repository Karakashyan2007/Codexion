#include "../includes/codexion.h"
#include <stdio.h>

void    init_cd()
{
    t_sim mil = {0};
    int i;

    i = 0;
    mil.config.coder_count = 4;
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
    cleanup_arrays(&mil);
}
int main(void)
{
    init_cd();
    return (0);
}