#include "../include/file_operations.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void fs_init(FileSystem *fs) {
    fat_init(&fs->fat);
    dir_init(&fs->root_dir);
    memset(fs->blocks, 0, sizeof(fs->blocks));
}

int fs_create_file(FileSystem *fs, const char *filename) {
    if (dir_find_entry(&fs->root_dir, filename) != NULL) return ERROR_EXISTS;
    int block = fat_allocate_block(&fs->fat);
    if (block < 0) return ERROR_NO_SPACE;
    int result = dir_add_entry(&fs->root_dir, filename, TYPE_FILE, block, 0);
    if (result != SUCCESS) {
        fat_free_block(&fs->fat, block);
        return result;
    }
    return SUCCESS;
}

int fs_delete_file(FileSystem *fs, const char *filename) {
    DirEntry *entry = dir_find_entry(&fs->root_dir, filename);
    if (entry == NULL) return ERROR_NOT_FOUND;
    if (entry->type != TYPE_FILE) return ERROR_INVALID;
    fat_free_chain(&fs->fat, entry->start_block);
    return dir_remove_entry(&fs->root_dir, filename);
}

int fs_write_file(FileSystem *fs, const char *filename, const uint8_t *data, uint32_t size) {
    DirEntry *entry = dir_find_entry(&fs->root_dir, filename);
    if (entry == NULL) return ERROR_NOT_FOUND;
    if (entry->type != TYPE_FILE) return ERROR_INVALID;
    fat_free_chain(&fs->fat, entry->start_block);
    int blocks_needed = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    if (blocks_needed == 0) blocks_needed = 1;
    if (fat_count_free_blocks(&fs->fat) < blocks_needed) return ERROR_NO_SPACE;
    int first_block = fat_allocate_block(&fs->fat);
    if (first_block < 0) return ERROR_NO_SPACE;
    entry->start_block = first_block;
    int current_block = first_block;
    uint32_t bytes_written = 0;
    while (bytes_written < size) {
        uint32_t bytes_to_write = (size - bytes_written > BLOCK_SIZE) ? 
                                   BLOCK_SIZE : (size - bytes_written);
        
        memcpy(fs->blocks[current_block].data, data + bytes_written, bytes_to_write);
        bytes_written += bytes_to_write;
        if (bytes_written < size) {
            int next_block = fat_allocate_block(&fs->fat);
            if (next_block < 0) {
                fat_free_chain(&fs->fat, first_block);
                return ERROR_NO_SPACE;
            }
            fat_set_next_block(&fs->fat, current_block, next_block);
            current_block = next_block;
        }
    }
    dir_update_entry(entry, size);
    return SUCCESS;
}

int fs_read_file(FileSystem *fs, const char *filename, uint8_t *buffer, uint32_t *size) {
    DirEntry *entry = dir_find_entry(&fs->root_dir, filename);
    if (entry == NULL) return ERROR_NOT_FOUND;
    if (entry->type != TYPE_FILE) return ERROR_INVALID;
    int current_block = entry->start_block;
    uint32_t bytes_read = 0;
    while (current_block != FAT_EOF && bytes_read < entry->size) {
        uint32_t bytes_to_read = (entry->size - bytes_read > BLOCK_SIZE) ? 
                                  BLOCK_SIZE : (entry->size - bytes_read);
        memcpy(buffer + bytes_read, fs->blocks[current_block].data, bytes_to_read);
        bytes_read += bytes_to_read;
        current_block = fat_get_next_block(&fs->fat, current_block);
    }
    *size = bytes_read;
    return SUCCESS;
}

int fs_create_directory(FileSystem *fs, const char *dirname) {
    if (dir_find_entry(&fs->root_dir, dirname) != NULL) return ERROR_EXISTS;
    int block = fat_allocate_block(&fs->fat);
    if (block < 0) return ERROR_NO_SPACE;
    int result = dir_add_entry(&fs->root_dir, dirname, TYPE_DIR, block, 0);
    if (result != SUCCESS) {
        fat_free_block(&fs->fat, block);
        return result;
    }
    return SUCCESS;
}

int fs_delete_directory(FileSystem *fs, const char *dirname) {
    DirEntry *entry = dir_find_entry(&fs->root_dir, dirname);
    if (entry == NULL) return ERROR_NOT_FOUND;
    if (entry->type != TYPE_DIR) return ERROR_INVALID;
    fat_free_block(&fs->fat, entry->start_block);
    return dir_remove_entry(&fs->root_dir, dirname);
}

void fs_list_directory(FileSystem *fs) { dir_list_entries(&fs->root_dir); }

void fs_display_stats(FileSystem *fs) {
    printf("\n=== File System Statistics ===\n");
    printf("Total files/directories: %d\n", dir_count_entries(&fs->root_dir));
    printf("Maximum entries: %d\n", NUM_INODES);
    fat_display(&fs->fat);
}

int fs_copy_file(FileSystem *fs, const char *src, const char *dest) {
    DirEntry *src_entry = dir_find_entry(&fs->root_dir, src);
    if (src_entry == NULL) return ERROR_NOT_FOUND;
    if (src_entry->type != TYPE_FILE) return ERROR_INVALID;
    if (dir_find_entry(&fs->root_dir, dest) != NULL) return ERROR_EXISTS;
    uint8_t *buffer = (uint8_t *)malloc(src_entry->size);
    if (buffer == NULL) return ERROR_NO_SPACE;
    uint32_t size;
    int result = fs_read_file(fs, src, buffer, &size);
    if (result != SUCCESS) {
        free(buffer);
        return result;
    }
    result = fs_create_file(fs, dest);
    if (result != SUCCESS) {
        free(buffer);
        return result;
    }
    result = fs_write_file(fs, dest, buffer, size);
    free(buffer);
    return result;
}

int fs_rename_file(FileSystem *fs, const char *oldname, const char *newname) {
    DirEntry *entry = dir_find_entry(&fs->root_dir, oldname);
    if (entry == NULL) return ERROR_NOT_FOUND;
    if (dir_find_entry(&fs->root_dir, newname) != NULL) return ERROR_EXISTS;
    strncpy(entry->name, newname, MAX_FILENAME - 1);
    entry->name[MAX_FILENAME - 1] = '\0';
    entry->modified = time(NULL);
    return SUCCESS;
}

void fs_defragment(FileSystem *fs) {
    printf("\n=== Starting Defragmentation ===\n");
    Block temp_blocks[NUM_BLOCKS];
    uint16_t new_fat[NUM_BLOCKS];
    int write_pos = 2;
    new_fat[0] = FAT_RESERVED;
    new_fat[1] = FAT_RESERVED;
    for (int i = 2; i < NUM_BLOCKS; i++) new_fat[i] = FAT_FREE;
    for (int i = 0; i < NUM_INODES; i++) {
        if (fs->root_dir.entries[i].in_use && fs->root_dir.entries[i].type == TYPE_FILE) {
            DirEntry *entry = &fs->root_dir.entries[i];
            int old_block = entry->start_block;
            int new_start = write_pos;
            int prev_new_block = -1;
            while (old_block != FAT_EOF && old_block >= 0 && old_block < NUM_BLOCKS) {
                memcpy(temp_blocks[write_pos].data, fs->blocks[old_block].data, BLOCK_SIZE);
                if (prev_new_block != -1) new_fat[prev_new_block] = write_pos;
                prev_new_block = write_pos;
                old_block = fs->fat.entries[old_block];
                write_pos++;
            }
            if (prev_new_block != -1) new_fat[prev_new_block] = FAT_EOF;
            entry->start_block = new_start;
        }
    }
    memcpy(fs->blocks, temp_blocks, sizeof(temp_blocks));
    for (int i = 0; i < NUM_BLOCKS; i++) fs->fat.entries[i] = new_fat[i];
    printf("Defragmentation complete!\n");
    printf("Blocks compacted. Free blocks are now contiguous.\n");
}
