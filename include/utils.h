#ifndef UTILS_H
#define UTILS_H

#include <curses.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define EDITOR_ROWS (int)((LINES*10)/11)
#define EDITOR_COLS (int)(COLS-4)

/**
 * What the caller should do after a handler returns.
 *
 * ACT_NONE means stay on the current screen. ACT_SAVE means the user
 * asked to write the file; the write itself is not implemented. ACT_QUIT
 * means leave the editor. Allocation failure also returns ACT_QUIT,
 * because every caller already treats that as "stop".
 */
typedef enum { ACT_NONE, ACT_QUIT, ACT_SAVE } Action;

/**
 * Key-handling mode stored in Editor.mode.
 *
 * Assign and compare these names only. VISUAL is 0, so a zeroed Editor
 * starts in VISUAL until a key sets the mode. The integer values are
 * not the old 0=normal, 1=insert, 2=visual literals.
 */
typedef enum { VISUAL, NORMAL, INSERT } Mode;

/**
 * One line of document text.
 *
 * buff is heap storage of length bytes. character is the last input
 * byte recorded for the line. The handlers do not read this struct yet;
 * the live line is Editor.line_buff.
 */
struct Line {
    char *buff;
    char character;
    int length;
};

/**
 * Cursor, mode, and the line currently being edited.
 *
 * cursor_row and cursor_col are cells in the editor window, not indexes
 * into line_buff. line_buff is the current line, NUL-terminated after a
 * successful handle_line_buff. line_buff_size is the allocated size,
 * including the NUL. character is the key most recently read by insert mode.
 */
struct Editor {
    int cursor_row;
    int cursor_col;
    Mode mode;
    char *line_buff;
    struct Line line;
    int line_buff_size;
    int character;
};

/** The session defined in notium.c. Zeroed, so mode starts as VISUAL. */
extern struct Editor editor;

/** Enter cbreak, noecho, color, and keypad. Pair with endwin() on exit. */
void ncurses_init(void);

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
 * Free the current line and allocate a zeroed 255-byte replacement.
 *
 * Previous line text is discarded. On malloc failure the old block has
 * already been freed and editor.line_buff is NULL.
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
 * Run the insert-mode key loop until the editor should close.
 *
 * Escape dispatches one normal-mode command. ACT_QUIT from that command,
 * from Enter's allocation, or from realloc ends the loop.
 *
 * @return ACT_QUIT when the caller should leave the editor. ACT_NONE when
 *         getch() returns 0.
 */
Action handle_insert_mode(WINDOW *footer, WINDOW *lines, WINDOW *editor);

/**
 * Blank the cell left of the cursor and end line_buff at that byte.
 *
 * line_idx is passed by value, so the caller's index stays put. No cell
 * changes when cursor_col is already at the left margin (column 5).
 *
 * @return ACT_NONE.
 */
Action handle_backspace(WINDOW *editor, int line_idx);

#endif
