#include "../include/utils.h"

#include <curses.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>


void ncurses_init(void) {
    initscr();
    cbreak();
    noecho();
    start_color();
    keypad(stdscr,TRUE);
}

int handle_normal_mode(WINDOW *footer_window) {
    char input[256];
    memset(input,0,256);
    mvwhline(footer_window,1,1,' ',editor.cursor_col-4);
    int index = 0;
    int c;
    int first_char = getch();
    if (first_char == ':') {
        mvwprintw(footer_window,1,1,":");
        index++;
        wrefresh(footer_window);
        while (1) {
            c = getch();
            if (c == '\n') {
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
                mvwprintw(footer_window,1,index+1," ");
                wmove(footer_window,1,index+1);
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
        return 1;
    } else {
        mvwprintw(footer_window,1,index+1,"Invalid Key. Switching back to normal mode :)");
        wrefresh(footer_window);
        return 1;
    }

    if (strcmp(input,"wq") == 0) {
        /* TODO: Add saving functionality */
        endwin();
        return -1;
    } else if (strcmp(input,"q") == 0) {
        endwin();
        return -1;
    } else if (strcmp(input,"w") == 0) {
        // Have to implement file saving functionality
        return 0;
    }
    else {
        return 0;
    }
}

int handle_carriage_return(WINDOW *lines,WINDOW *Editor) {
    // newline (when carriage return is pressed)
    editor.cursor_row++;
    editor.cursor_col = 5;
    mvwprintw(lines, editor.cursor_row, 1, "%d",editor.cursor_row);
    mvwhline(Editor,editor.cursor_row,6,' ',EDITOR_COLS-7);
    if (handle_line_buff() == -1) return -1;
    refresh();
    wrefresh(lines);
    wrefresh(Editor);
    return 0;
}

int handle_line_buff(void) {
    // printf("%s\n",editor.line_buff);
    // printf("Address: %p\n", (void *)editor.line_buff);
    // printf("First byte: %d\n", (unsigned char)editor.line_buff[0]);
    // free(editor.line_buff);
    // memset(editor.line_buff,0,0);
    //
    // editor.line_buff = (char*)malloc(255);
    // editor.line_buff_size = 255;
    // //Allocating 255bytes for a line... Later we could realloc() this if the size is exceeded
    free(editor.line_buff);
    editor.line_buff = NULL;

    editor.line_buff = malloc(255);

    if (editor.line_buff == NULL) {
        perror("malloc");
        return -1;
    }

    memset(editor.line_buff, 0, 255);
    editor.line_buff_size = 255;
    return 0;
}

// Code for the insert mode
// Calls the 'handle_normal_mode' function inside it.
// Returns -1 when the program is intended to be quitted like when :q,:wq etc.. is pressed
int handle_insert_mode(WINDOW *footer,WINDOW *lines,WINDOW *Editor) {
    int line_idx=0; //Using this variable for indexing in editor.line_buff
    if (handle_line_buff() == -1) return -1;
    while ((editor.character = getch())) {
        // wmove(editor,editor.cursor_row,Editor.cursor_col);
        // wrefresh(editor);
        if (editor.character == '\033') { // Normal Mode end
            editor.mode = handle_normal_mode(footer);
            if (editor.mode == -1) {
                return -1;
            }
            wrefresh(Editor);
            continue;
        }
        else if (editor.character == '\n') {
            FILE *log = fopen("debug.log", "w");
            fprintf(log, "%s\n", editor.line_buff);
            fclose(log);
            if (handle_carriage_return(lines,Editor) == -1) return -1;
            line_idx = 0; // resets the line_idx,the indexing of editor.line_buff would start from 0 again.
            continue;
        } else if (editor.character == KEY_BACKSPACE || editor.character == '\b' || editor.character == 127) {
            if (handle_backspace(Editor,line_idx) == 0) {
                // All went correct
            } else {
                return -1;
            }
        } else if (editor.character == KEY_LEFT) {
            /* Handling KEY_LEFT (<-) */

            if (editor.cursor_col > 5) {
                editor.cursor_col--;
                wmove(Editor,editor.cursor_row,editor.cursor_col);
                line_idx--;
                refresh();
                wrefresh(Editor);
            } else{}
            // It will run until we reach the end of the line
            // We could only get '\0' only if we go to end of the line using KEY_RIGHT
            while (editor.line_buff[line_idx] != '\0') {
                int left_char = getch();
                if (left_char == '\033') break; // Bug possibilities currently
                                                // Handling KEY_LEFT again inside the line_buff editing while loop,to provide flexibility over using left arrow key
                else if (left_char == KEY_LEFT) {
                    if (editor.cursor_col > 5) {
                        editor.cursor_col--;
                        line_idx--;
                        wmove(Editor,editor.cursor_row,editor.cursor_col);
                        refresh();
                        wrefresh(lines);
                        wrefresh(Editor);
                    } else{}
                    continue; // Continuing the iteration...
                } else if (left_char == KEY_BACKSPACE || left_char == '\b' || left_char == 127) {
                    // handle_backspace() could not be used here,we have to reconstruct the backspace feature here
                    if (editor.cursor_col > 5)  {
                        int bytes_copied = 0;
                        int i = 0;
                        int j = 0;

                        char edited_line[strlen(editor.line_buff)];
                        memset(edited_line,0,strlen(editor.line_buff));

                        memmove(edited_line,editor.line_buff,line_idx-1);
                        bytes_copied += line_idx-1;

                        j = line_idx-1;
                        i  = j+1;

                        memmove(edited_line+j,editor.line_buff+i,strlen(editor.line_buff)-bytes_copied);
                        edited_line[strlen(editor.line_buff)-1] = '\0';
                        strcpy(editor.line_buff,edited_line);
                        mvwhline(Editor,editor.cursor_row,5,' ',1);
                        mvwprintw(Editor, editor.cursor_row,5,"%s",edited_line);
                        line_idx--;
                        editor.cursor_col--;
                        wmove(Editor,editor.cursor_row,editor.cursor_col);
                        /* Refreshing order should remain same */
                        refresh();
                        wrefresh(lines);
                        wrefresh(Editor);
                        continue;
                    } else continue;
                }
                else {
                    char edited_line[editor.line_buff_size+1];
                    int i = 0;
                    // Making 'edited_line' and then duplicating it in the 'editor.line_buff'
                    // Re-rendering could be done here to refresh the editor window[probably using mvwhprintw again]
                    while (i != line_idx) {
                        edited_line[i] = editor.line_buff[i];
                        i++;
                    }
                    edited_line[i] = left_char;
                    // Appending characters of 'editor.line_buff' after the index 'i'
                    int j = i;
                    i++;
                    while(editor.line_buff[j] != '\0') {
                        edited_line[i] = editor.line_buff[j];
                        i++;
                        j++;
                    }
                    edited_line[i] = '\0';
                    mvwhline(Editor,editor.cursor_row,5,' ',1);
                    mvwprintw(Editor, editor.cursor_row,5,"%s",edited_line);
                    line_idx++;
                    editor.cursor_col++;
                    memset(editor.line_buff,0,editor.line_buff_size);
                    strcpy(editor.line_buff,edited_line);
                    wmove(Editor, editor.cursor_row, editor.cursor_col);
                    /* Order should remain like this */
                    refresh();
                    wrefresh(lines);
                    wrefresh(Editor);
                }
            }
            continue;
        }
        else {
            // Normal editor.character: check right boundary before printing
            int max_x = getmaxx(Editor);
            if (editor.cursor_col < max_x - 1) {
                mvwprintw(Editor, editor.cursor_row, editor.cursor_col, "%c", editor.character);
                editor.cursor_col++;
            }
        }
        // Updating editor.line_buff buffer in the 'struct Editor Editor' struct
        if (line_idx < editor.line_buff_size-1) {
            editor.line_buff[line_idx] = editor.character;
            line_idx++;
            editor.line_buff[line_idx] = '\0';
        } else {
            // Allocating 64bytes more if the line_idx exceeded 255
            if ((editor.line_buff = (char*)realloc(editor.line_buff,editor.line_buff_size+64)) == NULL) {
                // IF REALLOC FAILED
                perror("realloc");
                return -1;
            }
            editor.line_buff_size += 64;
            editor.line_buff[line_idx] = editor.character;
            line_idx++;
            editor.line_buff[line_idx] = '\0';
        }

        // refreshing the windows
        refresh();
        wrefresh(lines);
        wrefresh(Editor);
    }
    return 0;
}

int handle_backspace(WINDOW *Editor,int line_idx) {
    // Backspace: move back and delete editor.character
    if (editor.cursor_col > 5) {
        editor.cursor_col--;
        // replace the character to be deleted with " "(blank space)
        mvwprintw(Editor,editor.cursor_row,editor.cursor_col," ");
        // Text cursor would be moved one cell back and text editing would be continued from there
        wmove(Editor,editor.cursor_row,editor.cursor_col);
        line_idx--;
        editor.line_buff[line_idx] = '\0';
    }
    return 0;
}
