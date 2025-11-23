#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <stdbool.h>

#define BLOCK_SIZE 512
#define NUM_BLOCKS 1024
#define NUM_INODES 128
#define MAX_FILENAME 32
#define MAX_PATH 256
#define ROOT_DIR_BLOCK 1

#define FAT_FREE 0
#define FAT_EOF 0xFFFF
#define FAT_BAD 0xFFFE
#define FAT_RESERVED 0xFFFD

#define TYPE_FILE 0x01
#define TYPE_DIR 0x02

#define SUCCESS 0
#define ERROR_NOT_FOUND -1
#define ERROR_EXISTS -2
#define ERROR_NO_SPACE -3
#define ERROR_INVALID -4
#define ERROR_NOT_EMPTY -5

#endif