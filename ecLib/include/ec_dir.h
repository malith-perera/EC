#ifndef EC_DIR_H
#define EC_DIR_H

#include "ec_list.h"
#include "ec_var.h"

#include <time.h>
#include <stdbool.h>


typedef struct DirContent {
    long int modified_time;
    char dir_path[512];
    char name[256];
} DirContent;


EC_VAR_H(DirContent)
EC_LIST_H(DirContent)

DirContentList *
EC_Dir_Get_Content(char *base_path);


bool
EC_Is_Dir(char *dir);


#endif //EC_DIR_H
