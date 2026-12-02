#if !(defined(__sun) && defined(__SVR4))
    #error "Unsupported platform: Solaris required"
#endif

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(void) {
    fprintf(stderr, "usage: realpath <file_name>\n");
}

int main(int argc, char *argv[]) {
    char resolved_path[PATH_MAX];
    memset(resolved_path, 0, sizeof(PATH_MAX));

    char file_name[PATH_MAX];
    memset(file_name, 0, sizeof(PATH_MAX));

    if (argc != 2) {
        usage();
        exit(EXIT_FAILURE);
    }

    strcpy(file_name, argv[1]);

    if (realpath(file_name, resolved_path) == NULL) {
        fprintf(stderr, "ERROR: failed to resolve path %s: %s\n", file_name, strerror(errno));
        exit(EXIT_FAILURE);
    }

    fprintf(stdout, "%s\n", resolved_path);

    exit(EXIT_SUCCESS);
}
