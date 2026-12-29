#include "buff.h"

struct BuffUpdateResult buff_update(int line_idx) {
        // Updating editor.line.buff buffer in the 'struct Editor Editor' struct
        // if (BuffReturn.idx < editor.line.length-1) {
        struct BuffUpdateResult BuffReturn;
        BuffReturn.idx = line_idx;

        if ((size_t)BuffReturn.idx < editor.line.length-1) {
            editor.line.buff[BuffReturn.idx] = editor.line.character;
            BuffReturn.idx++;
            editor.line.buff[BuffReturn.idx] = '\0';
            document.length++;
        } else {
            // Allocating 64bytes more if the BuffReturn.idx exceeded 255
            if ((editor.line.buff = (char*)realloc(editor.line.buff,editor.line.length+64)) == NULL) {
                // IF REALLOC FAILED
                perror("realloc");
                BuffReturn.action = ACT_QUIT;
                return BuffReturn;
            }
            editor.line.length += 64;
            editor.line.buff[BuffReturn.idx] = editor.line.character;
            BuffReturn.idx++;
            editor.line.buff[BuffReturn.idx] = '\0';
            document.length++;
        }
        BuffReturn.action = ACT_NONE;
        return BuffReturn;
}
