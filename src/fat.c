#include "../include/fat.h"
#include <stdio.h>
#include <string.h>

void fat_init(FAT *fat) {
    fat->entries[0] = FAT_RESERVED;
    fat->entries[1] = FAT_RESERVED;
    for (int i = 2; i < NUM_BLOCKS; i++) fat->entries[i] = FAT_FREE;
}

int fat_allocate_block(FAT *fat) {
    for (int i = 2; i < NUM_BLOCKS; i++) {
        if (fat->entries[i] == FAT_FREE) {
            fat->entries[i] = FAT_EOF;
            return i;
        }
    }
    return ERROR_NO_SPACE;
}

void fat_free_block(FAT *fat, int block) { if (block >= 0 && block < NUM_BLOCKS) fat->entries[block] = FAT_FREE; }

void fat_free_chain(FAT *fat, int start_block) {
    int current = start_block;
    while (current != FAT_EOF && current >= 0 && current < NUM_BLOCKS) {
        int next = fat->entries[current];
        fat->entries[current] = FAT_FREE;
        current = next;
    }
}

int fat_get_next_block(FAT *fat, int block) {
    if (block >= 0 && block < NUM_BLOCKS) return fat->entries[block];
    return ERROR_INVALID;
}

void fat_set_next_block(FAT *fat, int block, int next) {
    if (block >= 0 && block < NUM_BLOCKS) fat->entries[block] = next;
}

int fat_count_free_blocks(FAT *fat) {
    int count = 0;
    for (int i = 2; i < NUM_BLOCKS; i++) { if (fat->entries[i] == FAT_FREE) count++; }
    return count;
}

void fat_display(FAT *fat) {
    int free = 0, used = 0, reserved = 0, bad = 0;
    
    for (int i = 0; i < NUM_BLOCKS; i++) {
        if (fat->entries[i] == FAT_FREE) free++;
        else if (fat->entries[i] == FAT_RESERVED) reserved++;
        else if (fat->entries[i] == FAT_BAD) bad++;
        else used++;
    }
    printf("\n=== FAT Statistics ===\n");
    printf("Total blocks: %d\n", NUM_BLOCKS);
    printf("Free blocks: %d\n", free);
    printf("Used blocks: %d\n", used);
    printf("Reserved blocks: %d\n", reserved);
    printf("Bad blocks: %d\n", bad);
    printf("Block size: %d bytes\n", BLOCK_SIZE);
    printf("Total capacity: %d KB\n", (NUM_BLOCKS * BLOCK_SIZE) / 1024);
    printf("Free space: %d KB\n", (free * BLOCK_SIZE) / 1024);
    printf("Used space: %d KB\n", (used * BLOCK_SIZE) / 1024);
    printf("======================\n");
}