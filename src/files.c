#include "files.h"

Action file_save(char *path,WINDOW *footer) {
    FILE *file = fopen(path,"a");
    if (file == NULL) {
        perror("Unable to create file\n");
        return ACT_QUIT;
    }
    size_t line_idx = 0;
    while (line_idx <= document.lines_allocated || line_idx <= document.line_point) {
        fprintf(file,"%s\n",document.lines[line_idx].buff);
        mvwprintw(footer,1,1,"Wrote %ld bytes\n",document.length);
        refresh();
        wrefresh(footer);
        line_idx++;
    }
    fclose(file);
    return ACT_NONE;
}
