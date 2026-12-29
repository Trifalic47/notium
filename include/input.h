/*
 * input.h: features for handling the input by the user
 */

#ifndef INPUT_H
#define INPUT_H

#include "notium.h"

/**
 * Free the current line and allocate a zeroed 255-byte replacement.
 *
 * Previous line text is discarded. On malloc failure the old block has
 * already been freed and editor.line.buff is NULL.
 *
 * @return ACT_NONE, or ACT_QUIT if malloc fails.
 */
Action handle_line_buff(void);

/**
 * Advance the cursor one screen row and attach an empty line buffer.
 *
 * @return ACT_QUIT if the new buffer cannot be allocated; otherwise ACT_NONE.
 */
Action handle_carriage_return(WINDOW *lines, WINDOW *editor);

/**
 * Blank the cell left of the cursor and end line.buff at that byte.
 *
 * line_idx is passed by value, so the caller's index stays put. No cell
 * changes when cursor_col is already at the left margin (column 5).
 *
 * @return ACT_NONE.
 */
struct BuffUpdateResult handle_backspace(WINDOW *editor, int line_idx);

/**
 * Parses the normal character inserted by the user in INSERT mode.
 */
Action handle_character_input(WINDOW *Editor);

/*
 * Parses KEY_LEFT in editor window
 */
struct BuffUpdateResult  handle_KEY_LEFT(WINDOW *Editor,WINDOW *lines,int line_idx);

/*
 * Parses KEY_RIGHT inside KEY_LEFT in editor window
 */
struct BuffUpdateResult handle_KEY_LEFT_RIGHT(WINDOW *Editor,int line_idx);

/*
 * Parses KEY_UP in editor window
 */
struct BuffUpdateResult handle_KEY_UP(WINDOW *editor,int line_idx);

#endif
