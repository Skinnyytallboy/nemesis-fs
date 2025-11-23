#ifndef FAT_H
#define FAT_H

#include "config.h"

typedef struct {
    uint16_t entries[NUM_BLOCKS];
} FAT;

void fat_init(FAT *fat);
int fat_allocate_block(FAT *fat);
void fat_free_block(FAT *fat, int block);
void fat_free_chain(FAT *fat, int start_block);
int fat_get_next_block(FAT *fat, int block);
void fat_set_next_block(FAT *fat, int block, int next);
int fat_count_free_blocks(FAT *fat);
void fat_display(FAT *fat);

#endif