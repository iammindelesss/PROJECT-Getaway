#include "menu.h"
#include "input.h"
#include <pspdebug.h>
extern Input g_input;
static int started=0, sel=0;
static const char* btns[4]={"Play Story Mode","Play Free Roam","Settings","Credits"};
void menu_init(void){started=0;sel=0;}
void menu_update(void){
  if(!started){ if(input_pressed(&g_input,PSP_CTRL_START)) started=1; return;}
  static int cd=0; if(cd>0){cd--;return;}
  if(input_pressed(&g_input,PSP_CTRL_UP)||g_input.pad.Ly<80){if(sel>0)sel--;cd=8;}
  if(input_pressed(&g_input,PSP_CTRL_DOWN)||g_input.pad.Ly>176){if(sel<3)sel++;cd=8;}
}
void menu_render(void){
  pspDebugScreenClear();
  pspDebugScreenSetXY(0,2);
  pspDebugScreenPrintf("PROJECT: GETAWAY\n\n");
  pspDebugScreenPrintf("Characters: Marcus (young black male),\n");
  pspDebugScreenPrintf("Walter (old white male),\n");
  pspDebugScreenPrintf("Chloe (young white female),\n");
  pspDebugScreenPrintf("Vince (middle-aged white male)\n\n");
  if(!started){ pspDebugScreenPrintf("                    Press START to start game\n"); }
  else {
    int i; for(i=0;i<4;i++){
      if(i==sel) pspDebugScreenPrintf("  > %s\n",btns[i]);
      else pspDebugScreenPrintf("    %s\n",btns[i]);
    }
  }
}
