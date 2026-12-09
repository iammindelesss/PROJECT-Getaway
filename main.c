#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include "menu.h"
#include "input.h"
PSP_MODULE_INFO("PROJECT: Getaway",0,1,1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);
Input g_input;
int main(int a,char**b){(void)a;(void)b;
 pspDebugScreenInit(); input_init(); menu_init();
 for(;;){input_update(&g_input);menu_update();menu_render();}
 sceKernelExitGame(); return 0;}
