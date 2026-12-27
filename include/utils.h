#ifndef UTILS_H
#define UTILS_H

#include <curses.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define EDITOR_ROWS (int)((LINES*10)/11)
#define EDITOR_COLS (int)(COLS-4)

typedef enum { ACT_NONE, ACT_QUIT, ACT_SAVE } Action;

struct Line {
    char *buff;
    char character;
    int length;
};

// extern struct Line line;
// Contains the information about the editor window and points to the @line
struct Editor {
    int cursor_row;
    int cursor_col;
    int mode;
    char *line_buff;
    struct Line line;
    int line_buff_size;
    int character;
};

extern struct Editor editor; // this is degfined in notium.c

void ncurses_init(void);
Action handle_normal_mode(WINDOW *footer_window);
Action handle_line_buff(void);
Action handle_carriage_return(WINDOW *lines,WINDOW *editor);
Action handle_insert_mode(WINDOW *footer,WINDOW *lines,WINDOW *editor);
Action handle_backspace(WINDOW *editor,int line_idx);

#endif
