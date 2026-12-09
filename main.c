#include <pspkernel.h>
#include <pspdebug.h>

PSP_MODULE_INFO("PROJECT: Getaway", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    pspDebugScreenInit();
    pspDebugScreenPrintf("PROJECT: Getaway\n");
    pspDebugScreenPrintf("Press HOME to exit.\n");
    sceKernelSleepThread();
    return 0;
}
