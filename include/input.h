#ifndef INPUT_H
#define INPUT_H
#include <pspctrl.h>
typedef struct{SceCtrlData pad;unsigned int pressed,held,released;}Input;
void input_init(void); void input_update(Input*);
int input_pressed(Input*,unsigned int);
#endif
