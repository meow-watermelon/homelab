#if !(defined(__sun) && defined(__SVR4))
    #error "Unsupported platform: Solaris required"
#endif

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void usage(void) {
    fprintf(stderr, "usage: readlink <file_name>\n");
}

int main(int argc, char *argv[]) {
    char buffer[PATH_MAX];
    memset(buffer, 0, sizeof(PATH_MAX));

    char file_name[PATH_MAX];
    memset(file_name, 0, sizeof(PATH_MAX));

    if (argc != 2) {
        usage();
        exit(EXIT_FAILURE);
    }

    strcpy(file_name, argv[1]);

    if (readlink(file_name, buffer, sizeof(buffer)) < 0) {
        fprintf(stderr, "ERROR: failed to read link %s: %s\n", file_name, strerror(errno));
        exit(EXIT_FAILURE);
    }

    fprintf(stdout, "%s\n", buffer);

    exit(EXIT_SUCCESS);
}
