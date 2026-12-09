#include "graphics.h"
#include <pspdisplay.h>
#include <pspge.h>
#include <string.h>

static unsigned int __attribute__((aligned(16))) list[262144];
static void *fbp0, *fbp1, *zbp;
static int cur = 0;

void gfx_init(void) {
    fbp0 = (void*) (0x44000000);
    fbp1 = (void*) (0x44000000 + (BUF_W * SCREEN_H * 4));
    zbp  = (void*) (0x44000000 + (BUF_W * SCREEN_H * 4 * 2));

    sceGuInit();
    sceGuStart(GU_DIRECT, list);
    sceGuDrawBuffer(GU_PSM_8888, fbp0, BUF_W);
    sceGuDispBuffer(SCREEN_W, SCREEN_H, fbp1, BUF_W);
    sceGuDepthBuffer(zbp, BUF_W);
    sceGuOffset(2048 - (SCREEN_W/2), 2048 - (SCREEN_H/2));
    sceGuViewport(2048, 2048, SCREEN_W, SCREEN_H);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCREEN_W, SCREEN_H);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuDepthFunc(GU_GEQUAL);
    sceGuFrontFace(GU_CW);
    sceGuShadeModel(GU_SMOOTH);
    sceGuEnable(GU_CULL_FACE);
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);
}

void gfx_term(void) { sceGuTerm(); }

void gfx_start_frame(void) {
    sceGuStart(GU_DIRECT, list);
    sceGuClearColor(0xFF101020);
    sceGuClearDepth(0);
    sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);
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
    struct Vertex { float x,y,z; unsigned int color; } __attribute__((packed));
    static struct Vertex verts[2][4];
    int i;
    for (i = 0; i < 4; i++) {
        verts[cur][i].z = 0.0f;
        verts[cur][i].color = color;
    }
    verts[cur][0].x = x; verts[cur][0].y = y;
    verts[cur][1].x = x+w; verts[cur][1].y = y;
    verts[cur][2].x = x; verts[cur][2].y = y+h;
    verts[cur][3].x = x+w; verts[cur][3].y = y+h;

    sceGuDisable(GU_TEXTURE_2D);
    sceGuColor(0xFFFFFFFF);
    sceGumDrawArray(GU_TRIANGLE_STRIP, GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_2D, 4, 0, verts[cur]);
    cur ^= 1;
}

void gfx_draw_text(int x, int y, const char *text, unsigned int color) {
    /* Minimal bitmap-less placeholder: draw a colored bar per char for visibility. */
    int i = 0;
    while (text[i]) {
        gfx_draw_rect(x + i*8, y, 6, 10, color);
        i++;
    }
}
