#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "site.h"

static void print_help(const char *prog)
{
    printf("Voxel Construction Site - terminal simulator (C99)\n");
    printf("Usage:\n");
    printf("  %s                 run a 30-frame demo\n", prog);
    printf("  %s --frames N      run N frames (1-1000)\n", prog);
    printf("  %s --blueprint     print the static blueprint\n", prog);
    printf("  %s --help          show this help\n", prog);
}

int main(int argc, char **argv)
{
    int frames = 30;
    Site s;
    int i;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_help(argv[0]);
            return 0;
        }
        if (strcmp(argv[i], "--blueprint") == 0) {
            site_blueprint();
            return 0;
        }
        if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) {
            frames = (int)strtol(argv[++i], NULL, 10);
            if (frames < 1 || frames > 1000) {
                fprintf(stderr, "Error: --frames must be between 1 and 1000.\n");
                return 1;
            }
            continue;
        }
        fprintf(stderr, "Error: unknown argument '%s'.\n", argv[i]);
        print_help(argv[0]);
        return 1;
    }

    site_init(&s, frames);
    while (s.frame < frames) {
        site_step(&s);
        site_render(&s);
    }

    printf("Simulation finished: %d frames, progress %d%%, %d trips.\n",
           s.frame, s.progress, s.trips);
    return 0;
}
