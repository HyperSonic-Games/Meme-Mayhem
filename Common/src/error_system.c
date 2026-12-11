
#include "error_system.h"

#include <stdio.h>
#include <stdlib.h>

noreturn void CrashAndBurn(void) {
    fprintf(
        stderr,
        "Well this is not suposed to happen...\n" \
        "please report this to us at https://github.com/HyperSonic-Games/"\
        "/Meme-Mayhem\nand add try to recreate the issue in a debug build"
    );
    abort();
}

noreturn void FailGracefully(const char* err_msg) {
    fprintf(
        stderr,
        "%s", err_msg
    );
    exit(EXIT_FAILURE);
}