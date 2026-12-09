#include "menu.h"
#include "graphics.h"
#include "input.h"
extern Input g_input;

static int started=0;
static int sel=0;
static const char* btns[4]={"Play Story Mode","Play Free Roam","Settings","Credits"};

void menu_init(void){started=0;sel=0;}

static int cooldown=0;
void menu_update(void){
  if(!started){
    if(input_pressed(&g_input,PSP_CTRL_START)) started=1;
    return;
  }
  if(cooldown>0){cooldown--;return;}
  if(input_pressed(&g_input,PSP_CTRL_UP)||g_input.pad.Ly<80){if(sel>0)sel--;cooldown=8;}
  if(input_pressed(&g_input,PSP_CTRL_DOWN)||g_input.pad.Ly>176){if(sel<3)sel++;cooldown=8;}
  if(input_pressed(&g_input,PSP_CTRL_CROSS)){ /* open selected */ }
}

void menu_render(void){
  gfx_clear(0xFF0A0A14);
  /* characters: young black male, old white male, young white female, middle-aged white male */
  gfx_rect(60,80,70,160,0xFF3A7A3A);   /* young black male */
  gfx_rect(150,70,70,170,0xFF7A7A7A);  /* old white male */
  gfx_rect(240,85,60,155,0xFFD47AB0);  /* young white female */
  gfx_rect(320,75,75,165,0xFF7A9AD4);  /* middle-aged white male */

  if(!started){
    gfx_text(280,250,"Press START to start game",0xFFFFFFFF);
  } else {
    int i;
    for(i=0;i<4;i++){
      unsigned int c=(i==sel)?0xFFFFD700:0xFFFFFFFF;
      if(i==sel) gfx_rect(300,170+i*22,170,18,0x40FFFFFF);
      gfx_text(305,174+i*22,btns[i],c);
    }
  }
}
