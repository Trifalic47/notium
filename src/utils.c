#include "notium.h"

void init(void) {
    // Allocates memory for 10lines as default
    document.lines = (struct Line*)malloc(sizeof(struct Line)*10);
    document.lines_capacity = 10;
    document.length = 0;
    document.lines_allocated = 0;
    document.line_point = 0;
}
