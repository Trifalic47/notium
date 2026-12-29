#include "buff.h"

Action buff_update(int line_idx) {
        // Updating editor.line.buff buffer in the 'struct Editor Editor' struct
        // if (line_idx < editor.line.length-1) {
        if (line_idx < editor.line.length-1) {
            editor.line.buff[line_idx] = editor.line.character;
            line_idx++;
            editor.line.buff[line_idx] = '\0';
        } else {
            // Allocating 64bytes more if the line_idx exceeded 255
            if ((editor.line.buff = (char*)realloc(editor.line.buff,editor.line.length+64)) == NULL) {
                // IF REALLOC FAILED
                perror("realloc");
                return ACT_QUIT;
            }
            editor.line.length += 64;
            editor.line.buff[line_idx] = editor.line.character;
            line_idx++;
            editor.line.buff[line_idx] = '\0';
        }
        return ACT_NONE;
}
