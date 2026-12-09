#ifndef INPUT_H
#define INPUT_H

#include <pspctrl.h>

typedef struct {
    SceCtrlData pad;
    unsigned int pressed;
    unsigned int held;
    unsigned int released;
} Input;

void input_init(void);
void input_update(Input *in);

int input_pressed(Input *in, unsigned int btn);
int input_held(Input *in, unsigned int btn);

#endif
