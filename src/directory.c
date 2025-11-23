#include "../include/directory.h"
#include <stdio.h>
#include <string.h>

void dir_init(Directory *dir) {
    for (int i = 0; i < NUM_INODES; i++) {
        dir->entries[i].in_use = false;
        dir->entries[i].name[0] = '\0';
        dir->entries[i].type = 0;
        dir->entries[i].start_block = 0;
        dir->entries[i].size = 0;
        dir->entries[i].created = 0;
        dir->entries[i].modified = 0;
    }
}

int dir_add_entry(Directory *dir, const char *name, uint8_t type, uint16_t start_block, uint32_t size) {
    if (dir_find_entry(dir, name) != NULL) return ERROR_EXISTS;
    for (int i = 0; i < NUM_INODES; i++) {
        if (!dir->entries[i].in_use) {
            strncpy(dir->entries[i].name, name, MAX_FILENAME - 1);
            dir->entries[i].name[MAX_FILENAME - 1] = '\0';
            dir->entries[i].type = type;
            dir->entries[i].start_block = start_block;
            dir->entries[i].size = size;
            dir->entries[i].created = time(NULL);
            dir->entries[i].modified = time(NULL);
            dir->entries[i].in_use = true;
            return SUCCESS;
        }
    }
    return ERROR_NO_SPACE;
}

int dir_remove_entry(Directory *dir, const char *name) {
    for (int i = 0; i < NUM_INODES; i++) {
        if (dir->entries[i].in_use && strcmp(dir->entries[i].name, name) == 0) {
            dir->entries[i].in_use = false;
            return SUCCESS;
        }
    }
    return ERROR_NOT_FOUND;
}

DirEntry* dir_find_entry(Directory *dir, const char *name) {
    for (int i = 0; i < NUM_INODES; i++) {
        if (dir->entries[i].in_use && strcmp(dir->entries[i].name, name) == 0) return &dir->entries[i];
    }
    return NULL;
}

void dir_list_entries(Directory *dir) {
    int count = 0;
    printf("\n%-32s %-8s %-10s %-20s\n", "Name", "Type", "Size", "Modified");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = 0; i < NUM_INODES; i++) {
        if (dir->entries[i].in_use) {
            char type_str[10];
            if (dir->entries[i].type == TYPE_FILE)      strcpy(type_str, "FILE");
            else if (dir->entries[i].type == TYPE_DIR)  strcpy(type_str, "DIR");
            else                                        strcpy(type_str, "UNKNOWN");
            
            char time_str[20];
            struct tm *tm_info = localtime(&dir->entries[i].modified);
            strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);
            printf("%-32s %-8s %-10u %s\n", 
                   dir->entries[i].name, type_str, dir->entries[i].size, time_str);
            count++;
        }
    }
    if (count == 0)     printf("(empty directory)\n");
    else                printf("\nTotal: %d item(s)\n", count);
}

int dir_count_entries(Directory *dir) {
    int count = 0;
    for (int i = 0; i < NUM_INODES; i++) { if (dir->entries[i].in_use) count++; }
    return count;
}

bool dir_is_empty(Directory *dir) { return dir_count_entries(dir) == 0; }

void dir_update_entry(DirEntry *entry, uint32_t size) {
    if (entry != NULL) {
        entry->size = size;
        entry->modified = time(NULL);
    }
}