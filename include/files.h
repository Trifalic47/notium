/*
 * files.h: Contains features and functions for various kind of file operations
 */

#ifndef FILES_H
#define FILES_H

#include "notium.h"

// Saving file with the help of struct Document
Action file_save(char *path,WINDOW *footer);

#endif
