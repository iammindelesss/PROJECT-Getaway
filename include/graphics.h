#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <pspgu.h>
#include <pspgum.h>

#define SCREEN_W 480
#define SCREEN_H 272
#define BUF_W 512

void gfx_init(void);
void gfx_term(void);
void gfx_start_frame(void);
void gfx_end_frame(void);
void gfx_clear(unsigned int color);
void gfx_draw_rect(int x, int y, int w, int h, unsigned int color);
void gfx_draw_text(int x, int y, const char *text, unsigned int color);

#endif
