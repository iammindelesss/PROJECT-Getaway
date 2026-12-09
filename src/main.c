#include <pspkernel.h>
#include <pspdebug.h>
#include "graphics.h"

PSP_MODULE_INFO("PROJECT: Getaway", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    gfx_init();

    for (;;) {
        gfx_start_frame();
        gfx_clear(0xFF101020);
        gfx_end_frame();
    }

    gfx_term();
    sceKernelExitGame();
    return 0;
}
