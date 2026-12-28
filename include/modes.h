/*
 * modes.h: functions containing code for the behavior of the modes in the editor
*/

#ifndef MODES_H
#define MODES_H

#include "notium.h"

/**
 * Read one normal-mode command from footer_window.
 *
 * ':' reads a command. "q" and "wq" call endwin() and return ACT_QUIT.
 * "w" sets editor.mode to NORMAL and returns ACT_SAVE. 'i' sets
 * editor.mode to INSERT and returns ACT_NONE. Any other first key prints
 * a normal-mode message but still sets editor.mode to INSERT, so the
 * insert loop keeps running.
 *
 * The Action is not written into editor.mode. ACT_QUIT is 1, and so is
 * NORMAL; storing the return value would turn a quit into normal mode.
 *
 * @return ACT_QUIT, ACT_SAVE, or ACT_NONE.
 */
Action handle_normal_mode(WINDOW *footer_window);

/**
 * Run the insert-mode key loop until the editor should close.
 *
 * Escape dispatches one normal-mode command. ACT_QUIT from that command,
 * from Enter's allocation, or from realloc ends the loop.
 *
 * @return ACT_QUIT when the caller should leave the editor. ACT_NONE when
 *         getch() returns 0.
 */
Action handle_insert_mode(WINDOW *footer, WINDOW *lines, WINDOW *editor);


#endif
