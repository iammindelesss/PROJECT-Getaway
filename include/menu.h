#ifndef MENU_H
#define MENU_H

typedef enum {
    MENU_MAIN,
    MENU_SETTINGS,
    MENU_STORY,
    MENU_FREE,
    MENU_EXIT
} MenuState;

void menu_init(void);
void menu_update(void);
void menu_render(void);
MenuState menu_state(void);
void menu_set(MenuState s);

#endif
