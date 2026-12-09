#include "input.h"

static unsigned int prev = 0;

void input_init(void) {
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
}

void input_update(Input *in) {
    sceCtrlReadBufferPositive(&in->pad, 1);
    in->held = in->pad.Buttons;
    in->pressed = in->held & ~prev;
    in->released = prev & ~in->held;
    prev = in->held;
}

int input_pressed(Input *in, unsigned int btn) { return (in->pressed & btn) != 0; }
int input_held(Input *in, unsigned int btn) { return (in->held & btn) != 0; }
