#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include "graphics.h"
#include "menu.h"
#include "input.h"

PSP_MODULE_INFO("PROJECT: Getaway", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

Input g_input;

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    gfx_init();
    input_init();
    menu_init();

    int running = 1;
    while (running) {
        input_update(&g_input);
        menu_update();
        if (menu_state() == MENU_EXIT) running = 0;

        gfx_start_frame();
        menu_render();
        gfx_end_frame();
    }

    gfx_term();
    sceKernelExitGame();
    return 0;
}
