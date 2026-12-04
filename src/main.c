#include "../includes/codexion.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	t_sim	sim = {0};

	// STEP 1: Validate argument count
	if (argc != 9)
	{
		printf("Error: invalid number of arguments\n");
		return (1);
	}
	// STEP 2: Store arguments in sim.config
	if (parse_config(&sim.config, argv) != 0)
	{
		printf("Error: invalid arguments\n");
		return (1);
	}
	// STEP 3: Allocate coders and dongles
	if (!init_arrays(&sim))
	{
		cleanup_arrays(&sim);
		return (1);
	}
    sim.start_time = get_time_ms();
	if (start_threads(&sim) != 0)
	{
        join_threads(&sim);
        cleanup_arrays(&sim);
		return(1);
    }
    join_threads(&sim);
    printf("Final counter: %d\n", sim.shared_counter);
	// STEP 4: Temporarily verify initialization
	printf("Initialized %d coders\n",
		sim.config.coder_count);
	// STEP 5: Free allocated memory
	cleanup_arrays(&sim);
	return (0);
	
}
