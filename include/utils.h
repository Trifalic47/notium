#ifndef UTILS_H
#define UTILS_H

#include <curses.h>

#define EDITOR_ROWS (int)(LINES/1.1)
#define EDITOR_COLS (int)COLS-4

struct Editor {
    int cursor_row;
    int cursor_col;
    int mode;
    char *line_buff;
    int line_buff_size;
    int character;
};

extern struct Editor editor;

void ncurses_init(void);
int handle_normal_mode(WINDOW *footer_window);
int handle_line_buff(void);
int handle_carriage_return(WINDOW *lines,WINDOW *editor);
int handle_insert_mode(WINDOW *footer,WINDOW *lines,WINDOW *editor);
int handle_backspace(WINDOW *editor,int line_idx);

#endif
