#include "modes.h"
#include "input.h"
#include "buff.h"
#include "notium.h"
#include "files.h"

Action handle_normal_mode(WINDOW *footer_window) {
    char input[256];
    memset(input,0,256);
    mvwhline(footer_window,1,1,' ',editor.cursor_col-4);
    int index = 0;
    int c;
    int first_char = getch();
    mvwprintw(footer_window,1,1," \n");
    refresh();
    wrefresh(footer_window);
    if (first_char == ':') {
        mvwprintw(footer_window,1,1,":");
        index++;
        wrefresh(footer_window);
        while (1) {
            c = getch();
            if (c == '\n') {
                input[index-1] = '\0';
                break;
            }
            input[index-1] = c;
            if (index == 255) {
                mvwprintw(footer_window,1,1,"Command limit exceeded\n");
                refresh();
                wrefresh(footer_window);
                break;
            }
            if (c == '\b' || c == 127 || c == KEY_BACKSPACE) {
                if (index <= 0) continue;
                mvwprintw(footer_window,1,index," ");
                wmove(footer_window,1,index);
                index--;
                refresh();
                wrefresh(footer_window);
                continue;
            }
            mvwprintw(footer_window,1,index+1,"%c",c);
            index++;
            refresh();
            wrefresh(footer_window);
        }
    } else if (first_char == 'i') {
        editor.mode = INSERT;
        return ACT_NONE;
    } else {
        /* The message says normal mode; insert mode is what keeps running. */
        mvwprintw(footer_window,1,index+1,"Invalid Key. Switching back to normal mode :)");
        wrefresh(footer_window);
        editor.mode = INSERT;
        return ACT_NONE;
    }

    if (strcmp(input,"wq") == 0) {
        /* TODO: Add saving functionality */
        endwin();
        return ACT_QUIT;
    } else if (strcmp(input,"q") == 0) {
        endwin();
        return ACT_QUIT;
    }else if (input[0] == 'w' && input[1] == ' ') {
        /* The file is not written yet. */
        char filename[256];
        int i = 2;
        int j = 0;
        while (input[i] != '\0') {
            if (input[i-1] == ' ' && input[i] == ' ') {
                i++;
                continue;
            }
            else {
                filename[j] = input[i];
                i++;
                j++;
            }
        }
        if (file_save(filename,footer_window) == ACT_QUIT) {
            return ACT_QUIT;
        } else {
            editor.mode = NORMAL;
            return ACT_SAVE;
        }
    } else {
        editor.mode = NORMAL;
        return ACT_NONE;
    }
}

Action handle_insert_mode(WINDOW *footer,WINDOW *lines,WINDOW *Editor) {
    int line_idx=0;
    if (handle_line_buff() == ACT_QUIT) return ACT_QUIT;
    while ((editor.line.character = getch())) {
        // wmove(editor,editor.cursor_row,Editor.cursor_col);
        // wrefresh(editor);
        if (editor.line.character == '\033') { // Normal Mode end
            Action action = handle_normal_mode(footer);
            if (action == ACT_QUIT) {
                return ACT_QUIT;
            }
            wrefresh(Editor);
            continue;
        }
        else if (editor.line.character == '\n') {
            FILE *log = fopen("debug.log", "w");
            fprintf(log, "%s\n", editor.line.buff);
            fclose(log);
            if (handle_carriage_return(lines,Editor) == ACT_QUIT) return ACT_QUIT;
            line_idx = 0; // resets the line_idx,the indexing of editor.line.buff would start from 0 again.
            continue;
        } else if (editor.line.character == KEY_BACKSPACE || editor.line.character == '\b' || editor.line.character == 127) {
            struct BuffUpdateResult BackspaceReturn = handle_backspace(Editor,line_idx);
            if (BackspaceReturn.action == ACT_NONE_CONTINUE) {
                // All went correct
                document.length--;
                line_idx = BackspaceReturn.idx;
                continue;
            } else {
                return ACT_QUIT;
            }
        } else if (editor.line.character == KEY_LEFT)  {
            struct BuffUpdateResult KEY_LEFT_RETURN = handle_KEY_LEFT(Editor,lines,line_idx);
            line_idx = KEY_LEFT_RETURN.idx;
            if (KEY_LEFT_RETURN.action == ACT_NONE_CONTINUE) {
                continue;
            } else if (KEY_LEFT_RETURN.action == ACT_NONE) {
            } else if (KEY_LEFT_RETURN.action == ACT_QUIT) {
                return ACT_QUIT;
            }
        } else if (editor.line.character == KEY_RIGHT) {
            // Didn't worked on it
            continue;
        }
        else {
            if(handle_character_input(Editor) == ACT_NONE) {
                // ACT_NONE
            } else {
                return ACT_QUIT;
            }
        }

        struct BuffUpdateResult BuffReturn = buff_update(line_idx);
        if (BuffReturn.action == ACT_QUIT) {
            return ACT_QUIT;
        }else {
            line_idx = BuffReturn.idx;
        }

        // refreshing the windows
        refresh();
        wrefresh(lines);
        wrefresh(Editor);
    }
    return ACT_NONE;
}

