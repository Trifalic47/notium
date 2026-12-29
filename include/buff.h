#ifndef BUFF_H
#define BUFF_H

#include "notium.h"

// Contains the needed values that needed to be returned from buff_update() like functions
struct BuffUpdateResult {
    int idx;
    Action action;
};

struct BuffUpdateResult buff_update(int line_idx);

#endif
