#include "menu.h"
#include "graphics.h"
#include "input.h"
#include <string.h>

static MenuState state = MENU_MAIN;
static int sel = 0;
static const char *main_items[] = {"Story Mode", "Free Mode", "Settings", "Credits", "Exit"};
static const int main_n = 5;

void menu_init(void) { state = MENU_MAIN; sel = 0; }
MenuState menu_state(void) { return state; }
void menu_set(MenuState s) { state = s; sel = 0; }

static void draw_title(void) {
    gfx_draw_rect(0, 0, SCREEN_W, 40, 0xFF000000 | 0x20);
    gfx_draw_text(140, 12, "PROJECT: GETAWAY", 0xFF00D4FF);
    gfx_draw_text(120, 28, "GTA-INSPIRED PSP HOMEBREW", 0xFFAAAAAA);
}

void menu_update(void) {
    extern Input g_input;
    if (input_pressed(&g_input, PSP_CTRL_UP)) { if (sel > 0) sel--; }
    if (input_pressed(&g_input, PSP_CTRL_DOWN)) { if (sel < main_n-1) sel++; }
    if (input_pressed(&g_input, PSP_CTRL_CROSS)) {
        switch (sel) {
            case 0: state = MENU_STORY; break;
            case 1: state = MENU_FREE; break;
            case 2: state = MENU_SETTINGS; break;
            case 3: break;
            case 4: state = MENU_EXIT; break;
        }
    }
    if (input_pressed(&g_input, PSP_CTRL_CIRCLE)) { state = MENU_MAIN; sel = 0; }
}

void menu_render(void) {
    gfx_clear(0xFF0A0A14);
    draw_title();
    if (state == MENU_MAIN) {
        /* Three main characters standing together, GTA5-style lineup (right side) */
        gfx_draw_rect(300, 95, 45, 120, 0xFF4A90D9); /* Marcus */
        gfx_draw_rect(350, 85, 45, 130, 0xFFD94A4A); /* Diego  */
        gfx_draw_rect(400, 100, 45, 115, 0xFF4AD97A); /* Rex    */
        gfx_draw_text(300, 220, "MARCUS", 0xFF4A90D9);
        gfx_draw_text(350, 220, "DIEGO",  0xFFD94A4A);
        gfx_draw_text(405, 220, "REX",    0xFF4AD97A);

        int i;
        for (i = 0; i < main_n; i++) {
            unsigned int c = (i == sel) ? 0xFFFFD700 : 0xFFFFFFFF;
            if (i == sel) gfx_draw_rect(20, 80 + i*36, 260, 28, 0x40FFFFFF);
            gfx_draw_text(30, 86 + i*36, main_items[i], c);
        }
        gfx_draw_text(20, 250, "UP/DOWN navigate  X select  O back", 0xFF888888);
    } else if (state == MENU_SETTINGS) {
        gfx_draw_text(60, 80, "SETTINGS", 0xFFFFD700);
        gfx_draw_text(60, 110, "Brightness: 100%", 0xFFFFFFFF);
        gfx_draw_text(60, 130, "Volume: 80%", 0xFFFFFFFF);
        gfx_draw_text(60, 150, "Controls: Default", 0xFFFFFFFF);
        gfx_draw_text(60, 170, "Language: English", 0xFFFFFFFF);
        gfx_draw_text(40, 250, "O back to main menu", 0xFF888888);
    } else if (state == MENU_STORY) {
        gfx_draw_text(60, 80, "STORY MODE", 0xFFFFD700);
        gfx_draw_text(60, 110, "Chapter 1: Los Santos Arrival", 0xFFFFFFFF);
        gfx_draw_text(60, 130, "Press X to begin mission...", 0xFFAAAAAA);
        gfx_draw_text(40, 250, "O back to main menu", 0xFF888888);
    } else if (state == MENU_FREE) {
        gfx_draw_text(60, 80, "FREE MODE", 0xFFFFD700);
        gfx_draw_text(60, 110, "Open world - Los Santos", 0xFFFFFFFF);
        gfx_draw_text(60, 130, "Spawning player...", 0xFFAAAAAA);
        gfx_draw_text(40, 250, "O back to main menu", 0xFF888888);
    }
}
