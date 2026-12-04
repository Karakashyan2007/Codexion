#include "../includes/codexion.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static int is_number(char *str)
{
    int i;
    long num;

    i = 0;
    num = 0;
    if (str[0] == '\0')
        return (0);
    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9')
            return (0);
        if (num > (2147483647L - (str[i] - '0')) / 10)
        {
            return(0);
        }
        num = num * 10 + (str[i] - '0');
        i++;
    }
    return (1);
}

int	parse_config(t_config *config, char **argv)
{
    int	i;

	i = 1;
	while (i <= 7)
	{
		if (!is_number(argv[i]))
			return (1);
		i++;
	}
	config->coder_count = atoi(argv[1]);
	config->burnout_ms = atoi(argv[2]);
	config->compile_ms = atoi(argv[3]);
	config->debug_ms = atoi(argv[4]);
	config->refactor_ms = atoi(argv[5]);
	config->required_compiles = atoi(argv[6]);
	config->dongle_cooldown_ms = atoi(argv[7]);
    if (config->coder_count == 0 || config->required_compiles == 0)
    {    
        return (1);
    }
	if (strcmp(argv[8], "fifo") == 0)
		config->scheduler = POLICY_FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		config->scheduler = POLICY_EDF;
	else
		return (1);
	return (0);
}

