/*
 * win_draw.h: functions for drawing editor's window
*/

#ifndef WIN_DRAW_H
#define WIN_DRAW_H

#include "notium.h"

/** Enter cbreak, noecho, color, and keypad. Pair with endwin() on exit. */
void ncurses_init(void);

#endif
