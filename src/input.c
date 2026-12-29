/*
 * input.c: implementation of the function declaration in input.h
*/

#include "input.h"

Action handle_carriage_return(WINDOW *lines,WINDOW *Editor) {
    editor.cursor_row++;
    editor.cursor_col = 5;
    mvwprintw(lines, editor.cursor_row, 1, "%d",editor.cursor_row);
    mvwhline(Editor,editor.cursor_row,6,' ',EDITOR_COLS-7);
    if (handle_line_buff() == ACT_QUIT) return ACT_QUIT;
    refresh();
    wrefresh(lines);
    wrefresh(Editor);
    return ACT_NONE;
}

Action handle_line_buff(void) {
    free(editor.line.buff);
    editor.line.buff = NULL;

    editor.line.buff = malloc(255);

    if (editor.line.buff == NULL) {
        perror("malloc");
        return ACT_QUIT;
    }

    memset(editor.line.buff, 0, 255);
    editor.line.length = 255;
    return ACT_NONE;
}

struct BuffUpdateResult handle_backspace(WINDOW *Editor,int line_idx) {
    // Backspace: move back and delete editor.line.character
    struct BuffUpdateResult BuffReturn;
    BuffReturn.idx = 0;
    BuffReturn.idx = BuffReturn.idx;
    size_t len = strlen(editor.line.buff);
    if (editor.cursor_col > 5 && BuffReturn.idx > 0 && (size_t)line_idx <= len) {
        editor.cursor_col--;
        // replace the character to be deleted with " "(blank space)
        mvwprintw(Editor,editor.cursor_row,editor.cursor_col," ");
        // Text cursor would be moved one cell back and text editing would be continued from there
        wmove(Editor,editor.cursor_row,editor.cursor_col);
        BuffReturn.idx--;
        editor.line.buff[BuffReturn.idx] = '\0';
    }
    BuffReturn.action = ACT_NONE;
    return BuffReturn;
}

Action handle_character_input(WINDOW *Editor) {
    // Normal editor.line.character: check right boundary before printing
    int max_x = getmaxx(Editor);
    if (editor.cursor_col < max_x - 1) {
        mvwprintw(Editor, editor.cursor_row, editor.cursor_col, "%c", editor.line.character);
        editor.cursor_col++;
    }
    return ACT_NONE;
}
