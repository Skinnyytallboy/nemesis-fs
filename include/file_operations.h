#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include "config.h"
#include "fat.h"
#include "directory.h"

typedef struct {
    uint8_t data[BLOCK_SIZE];
} Block;

typedef struct {
    FAT fat;
    Directory root_dir;
    Block blocks[NUM_BLOCKS];
} FileSystem;

void fs_init(FileSystem *fs);
int fs_create_file(FileSystem *fs, const char *filename);
int fs_delete_file(FileSystem *fs, const char *filename);
int fs_write_file(FileSystem *fs, const char *filename, const uint8_t *data, uint32_t size);
int fs_read_file(FileSystem *fs, const char *filename, uint8_t *buffer, uint32_t *size);
int fs_create_directory(FileSystem *fs, const char *dirname);
int fs_delete_directory(FileSystem *fs, const char *dirname);
void fs_list_directory(FileSystem *fs);
void fs_display_stats(FileSystem *fs);
int fs_copy_file(FileSystem *fs, const char *src, const char *dest);
int fs_rename_file(FileSystem *fs, const char *oldname, const char *newname);
void fs_defragment(FileSystem *fs);

#endif