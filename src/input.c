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

    editor.line.buff = (char*)malloc(255);

    if (editor.line.buff == NULL) {
        perror("malloc");
        return ACT_QUIT;
    }

    memset(editor.line.buff, 0, 255);
    editor.line.length = 255;
    if (document.lines_allocated < document.lines_capacity) {
        document.lines[document.line_point] = editor.line;
        if (document.line_point == 0); // skip for the line number 0
        else {
            document.line_point++;
            document.lines_allocated++;
        }
    } else {
        size_t new_cap = 10;
        document.lines_capacity += new_cap; // increasing the counter for the total capacity of lines in struct Document document
        // realloc the document.lines and allocate on *tmp
        struct Line *tmp = realloc(document.lines,new_cap * sizeof *tmp);
        if (tmp == NULL)
            // Realloc failed
            return ACT_QUIT;
        document.lines = tmp;
    }
    return ACT_NONE;
}

struct BuffUpdateResult handle_backspace(WINDOW *Editor,int line_idx) {
    // Backspace: move back and delete editor.line.character
    struct BuffUpdateResult BuffReturn;
    BuffReturn.idx = 0;
    BuffReturn.idx = line_idx;
    size_t len = strlen(editor.line.buff);
    if (editor.cursor_col > 5 && BuffReturn.idx > 0 && (size_t)BuffReturn.idx == len) {
        editor.cursor_col--;
        // replace the character to be deleted with " "(blank space)
        mvwprintw(Editor,editor.cursor_row,editor.cursor_col," ");
        // Text cursor would be moved one cell back and text editing would be continued from there
        wmove(Editor,editor.cursor_row,editor.cursor_col);
        BuffReturn.idx--;
        editor.line.buff[BuffReturn.idx] = '\0';
    }
    refresh();
    wrefresh(Editor);
    BuffReturn.action = ACT_NONE_CONTINUE;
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

struct BuffUpdateResult  handle_KEY_LEFT(WINDOW *Editor,WINDOW *lines,int line_idx){
    /* Handling KEY_LEFT (<-) */
    struct BuffUpdateResult BuffResult;
    BuffResult.idx = line_idx;

    if (editor.cursor_col > 5) {
        editor.cursor_col--;
        wmove(Editor,editor.cursor_row,editor.cursor_col);
        BuffResult.idx--;
        refresh();
        wrefresh(Editor);
    } else{}
    // It will run until we reach the end of the line
    // We could only get '\0' only if we go to end of the line using KEY_RIGHT
    while (editor.line.buff[BuffResult.idx] != '\0') {
        int left_char = getch();
        if (left_char == '\033') break;
        else if (left_char == KEY_RIGHT || left_char==261) {
            if (editor.cursor_col > 5 && (size_t)BuffResult.idx <= strlen(editor.line.buff) && editor.line.buff[BuffResult.idx] != '\0') {
                struct BuffUpdateResult Buff_RIGHT = handle_KEY_LEFT_RIGHT(Editor,BuffResult.idx);
                BuffResult.idx = Buff_RIGHT.idx;
                if (Buff_RIGHT.action == ACT_NONE) {
                        // nothing will happen
                } else if (Buff_RIGHT.action == ACT_NONE_CONTINUE) {
                    // KEY_RIGHT worked properly
                    continue;
                }else {
                    BuffResult.action = ACT_QUIT;
                    return BuffResult;
                }
            } else continue;
        }
        else if (left_char == KEY_LEFT) {
            if (editor.cursor_col > 5) {
                editor.cursor_col--;
                BuffResult.idx--;
                wmove(Editor,editor.cursor_row,editor.cursor_col);
                refresh();
                wrefresh(lines);
                wrefresh(Editor);
            } else{}
            continue;
        } else if (left_char == KEY_BACKSPACE || left_char == '\b' || left_char == 127) { size_t len = strlen(editor.line.buff);
            if (editor.cursor_col > 5 && BuffResult.idx >= 0 && (size_t)BuffResult.idx <= len) {
                /* shift the tail, including '\0', one place left (unused byte) */
                memmove(editor.line.buff + BuffResult.idx - 1,
                        editor.line.buff + BuffResult.idx,
                        len - BuffResult.idx + 1);

                BuffResult.idx--;
                editor.cursor_col--;

                mvwhline(Editor, editor.cursor_row, 5, ' ', len);
                mvwaddstr(Editor, editor.cursor_row, 5, editor.line.buff);
                wmove(Editor, editor.cursor_row, editor.cursor_col);
                wrefresh(Editor);
                continue;
            }else {
                continue;
            }
        }
        else {
            char edited_line[editor.line.length+1];
            int i = 0;
            // Making 'edited_line' and then duplicating it in the 'editor.line.buff'
            // Re-rendering could be done here to refresh the editor window[probably using mvwhprintw again]
            while (i != BuffResult.idx) {
                edited_line[i] = editor.line.buff[i];
                i++;
            }
            edited_line[i] = left_char;
            // Appending characters of 'editor.line.buff' after the index 'i'
            int j = i;
            i++;
            while(editor.line.buff[j] != '\0') {
                edited_line[i] = editor.line.buff[j];
                i++;
                j++;
            }
            edited_line[i] = '\0';
            mvwhline(Editor,editor.cursor_row,5,' ',1);
            mvwprintw(Editor, editor.cursor_row,5,"%s",edited_line);
            BuffResult.idx++;
            editor.cursor_col++;
            memset(editor.line.buff,0,editor.line.length);
            strcpy(editor.line.buff,edited_line);
            wmove(Editor, editor.cursor_row, editor.cursor_col);
            /* Order should remain like this */
            refresh();
            wrefresh(lines);
            wrefresh(Editor);
        }
    }
    BuffResult.action = ACT_NONE_CONTINUE;
    return BuffResult;
}

struct BuffUpdateResult handle_KEY_LEFT_RIGHT(WINDOW *Editor,int line_idx) {
    struct BuffUpdateResult Buff;
    Buff.idx = 0;
    Buff.idx = line_idx;
    Buff.idx++;
    editor.cursor_col++;

    // wmove(Editor,editor.cursor_row,Buff.idx);
    wmove(Editor,editor.cursor_row,editor.cursor_col);
    refresh();
    wrefresh(Editor);

    Buff.action = ACT_NONE_CONTINUE;
    return Buff;
}
