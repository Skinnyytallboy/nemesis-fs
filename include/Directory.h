#ifndef DIRECTORY_H
#define DIRECTORY_H

#include "config.h"
#include "fat.h"
#include <time.h>

typedef struct {
    char name[MAX_FILENAME];
    uint8_t type;
    uint16_t start_block;
    uint32_t size;
    time_t created;
    time_t modified;
    bool in_use;
} DirEntry;

typedef struct {
    DirEntry entries[NUM_INODES];
} Directory;

void dir_init(Directory *dir);
int dir_add_entry(Directory *dir, const char *name, uint8_t type, uint16_t start_block, uint32_t size);
int dir_remove_entry(Directory *dir, const char *name);
DirEntry* dir_find_entry(Directory *dir, const char *name);
void dir_list_entries(Directory *dir);
int dir_count_entries(Directory *dir);
bool dir_is_empty(Directory *dir);
void dir_update_entry(DirEntry *entry, uint32_t size);

#endif