#include "graphics.h"
#include <pspdisplay.h>
#include <pspge.h>
#include <string.h>

static unsigned int __attribute__((aligned(16))) list[262144];

void gfx_init(void) {
    void *fbp0 = (void*)0x44000000;
    void *fbp1 = (void*)(0x44000000 + (512 * 272 * 4));

    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, fbp0, 512);
    sceGuDispBuffer(480, 272, fbp1, 512);
    sceGuOffset(2048 - (480/2), 2048 - (272/2));
    sceGuViewport(2048, 2048, 480, 272);
    sceGuScissor(0, 0, 480, 272);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);
}

void gfx_term(void) { sceGuTerm(); }

void gfx_start_frame(void) {
    sceGuStart(GU_DIRECT, list);
    sceGuClearColor(0xFF101020);
    sceGuClear(GU_COLOR_BUFFER_BIT);
}

void gfx_end_frame(void) {
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuSwapBuffers();
}

void gfx_clear(unsigned int color) {
    sceGuClearColor(color);
    sceGuClear(GU_COLOR_BUFFER_BIT);
}

void gfx_draw_rect(int x, int y, int w, int h, unsigned int color) {
    struct V { float x, y, z; unsigned int color; } __attribute__((packed));
    static struct V v[4];
    v[0].x=x; v[0].y=y; v[0].z=0; v[0].color=color;
    v[1].x=x+w; v[1].y=y; v[1].z=0; v[1].color=color;
    v[2].x=x; v[2].y=y+h; v[2].z=0; v[2].color=color;
    v[3].x=x+w; v[3].y=y+h; v[3].z=0; v[3].color=color;
    sceGuDisable(GU_TEXTURE_2D);
    sceGuShadeModel(GU_FLAT);
    sceGuDrawArray(GU_TRIANGLE_STRIP, GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D, 4, 0, v);
}

void gfx_draw_text(int x, int y, const char *text, unsigned int color) {
    int i = 0;
    while (text[i]) {
        gfx_draw_rect(x + i*8, y, 6, 10, color);
        i++;
    }
}
