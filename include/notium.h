#ifndef UTILS_H
#define UTILS_H

#include <curses.h>

#ifndef USE_NCURSES
#error "Build with -DUSE_NCURSES and -lncurses (use the Makefile)"
#endif

#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

#if defined(__linux__) || defined (__apple__)
#include <unistd.h>
#endif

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
typedef enum { ACT_NONE, ACT_QUIT, ACT_SAVE, ACT_NONE_CONTINUE} Action;

/**
 * Key-handling mode stored in Editor.mode.
 *
 * Assign and compare these names only. VISUAL is 0, so a zeroed Editor
 * starts in VISUAL until a key sets the mode. The integer values are
 * not the old 0=normal, 1=insert, 2=visual literals.
 */
typedef enum { VISUAL, NORMAL, INSERT } Mode;

/** One line. length is the allocated size of buff, including the NUL. */
struct Line {
    char *buff;
    int character; /* last getch() value; KEY_* does not fit in a char */
    size_t length;
};

/* Cursor, mode, and the line currently being edited. */
struct Editor {
    int cursor_row;
    int cursor_col;
    Mode mode;
    struct Line line;
};

// Contains the needed values that needed to be returned from buff_update() like functions
struct BuffUpdateResult {
    int idx;
    Action action;
};

struct Document {
    struct Line *lines;
    size_t line_point;
    size_t lines_allocated;
    size_t lines_capacity;
    size_t length;
};

extern struct Document document;

/** The session defined in notium.c. Zeroed, so mode starts as VISUAL. */
extern struct Editor editor;

// initialization for structs,variables and more..
void init(void);

#endif
