#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/file_operations.h"

void print_menu() {
    printf("\n========================================\n");
    printf("   FAT File System Simulator\n");
    printf("========================================\n");
    printf("1.  Create File\n");
    printf("2.  Delete File\n");
    printf("3.  Write to File\n");
    printf("4.  Read from File\n");
    printf("5.  Create Directory\n");
    printf("6.  Delete Directory\n");
    printf("7.  List Directory\n");
    printf("8.  Display Statistics\n");
    printf("9.  Copy File (Bonus)\n");
    printf("10. Rename File (Bonus)\n");
    printf("11. Defragment (Bonus)\n");
    printf("12. Display FAT Table (Bonus)\n");
    printf("0.  Exit\n");
    printf("========================================\n");
    printf("Enter your choice: ");
}

void handle_create_file(FileSystem *fs) {
    char filename[MAX_FILENAME];
    printf("Enter filename: ");
    scanf("%s", filename);
    
    int result = fs_create_file(fs, filename);
    if (result == SUCCESS) printf("File '%s' created successfully!\n", filename);
    else if (result == ERROR_EXISTS) printf("Error: File already exists!\n");
    else if (result == ERROR_NO_SPACE) printf("Error: No space available!\n");
    else printf("Error: Failed to create file!\n");
}

void handle_delete_file(FileSystem *fs) {
    char filename[MAX_FILENAME];
    printf("Enter filename: ");
    scanf("%s", filename);
    
    int result = fs_delete_file(fs, filename);
    if (result == SUCCESS) printf("File '%s' deleted successfully!\n", filename);
    else if (result == ERROR_NOT_FOUND) printf("Error: File not found!\n");
    else if (result == ERROR_INVALID) printf("Error: Not a file!\n");
    else printf("Error: Failed to delete file!\n");
}

void handle_write_file(FileSystem *fs) {
    char filename[MAX_FILENAME];
    char content[4096];
    printf("Enter filename: ");
    scanf("%s", filename);
    printf("Enter content (max 4095 chars): ");
    getchar();
    fgets(content, sizeof(content), stdin);
    size_t len = strlen(content);
    if (len > 0 && content[len-1] == '\n') {
        content[len-1] = '\0';
        len--;
    }
    int result = fs_write_file(fs, filename, (uint8_t*)content, len);
    if (result == SUCCESS) printf("Data written to '%s' successfully! (%zu bytes)\n", filename, len);
    else if (result == ERROR_NOT_FOUND) printf("Error: File not found!\n");
    else if (result == ERROR_NO_SPACE) printf("Error: No space available!\n");
    else if (result == ERROR_INVALID) printf("Error: Not a file!\n");
    else printf("Error: Failed to write to file!\n");
}

void handle_read_file(FileSystem *fs) {
    char filename[MAX_FILENAME];
    uint8_t buffer[65536]; // 64KB buffer
    uint32_t size;
    printf("Enter filename: ");
    scanf("%s", filename);
    int result = fs_read_file(fs, filename, buffer, &size);
    if (result == SUCCESS) {
        printf("\n=== Contents of '%s' ===\n", filename);
        printf("%.*s\n", size, buffer);
        printf("=== End of file (%u bytes) ===\n", size);
    }else if (result == ERROR_NOT_FOUND) printf("Error: File not found!\n");
    else if (result == ERROR_INVALID) printf("Error: Not a file!\n");
    else printf("Error: Failed to read file!\n");
}

void handle_create_directory(FileSystem *fs) {
    char dirname[MAX_FILENAME];
    printf("Enter directory name: ");
    scanf("%s", dirname);
    int result = fs_create_directory(fs, dirname);
    if (result == SUCCESS) printf("Directory '%s' created successfully!\n", dirname);
    else if (result == ERROR_EXISTS) printf("Error: Directory already exists!\n");
    else if (result == ERROR_NO_SPACE) printf("Error: No space available!\n");
    else printf("Error: Failed to create directory!\n");
}

void handle_delete_directory(FileSystem *fs) {
    char dirname[MAX_FILENAME];
    printf("Enter directory name: ");
    scanf("%s", dirname);
    int result = fs_delete_directory(fs, dirname);
    if (result == SUCCESS) printf("Directory '%s' deleted successfully!\n", dirname);
    else if (result == ERROR_NOT_FOUND) printf("Error: Directory not found!\n");
    else if (result == ERROR_INVALID) printf("Error: Not a directory!\n");
    else printf("Error: Failed to delete directory!\n");
}

void handle_copy_file(FileSystem *fs) {
    char src[MAX_FILENAME], dest[MAX_FILENAME];
    printf("Enter source filename: ");
    scanf("%s", src);
    printf("Enter destination filename: ");
    scanf("%s", dest);
    
    int result = fs_copy_file(fs, src, dest);
    if (result == SUCCESS) printf("File copied from '%s' to '%s' successfully!\n", src, dest);
    else if (result == ERROR_NOT_FOUND) printf("Error: Source file not found!\n");
    else if (result == ERROR_EXISTS) printf("Error: Destination file already exists!\n");
    else if (result == ERROR_NO_SPACE) printf("Error: No space available!\n");
    else if (result == ERROR_INVALID) printf("Error: Source is not a file!\n");
    else printf("Error: Failed to copy file!\n");
}

void handle_rename_file(FileSystem *fs) {
    char oldname[MAX_FILENAME], newname[MAX_FILENAME];
    printf("Enter current filename: ");
    scanf("%s", oldname);
    printf("Enter new filename: ");
    scanf("%s", newname);
    
    int result = fs_rename_file(fs, oldname, newname);
    if (result == SUCCESS) printf("File renamed from '%s' to '%s' successfully!\n", oldname, newname);
    else if (result == ERROR_NOT_FOUND) printf("Error: File not found!\n");
    else if (result == ERROR_EXISTS) printf("Error: A file with the new name already exists!\n");
    else printf("Error: Failed to rename file!\n");
}

int main() {
    FileSystem fs;
    int choice;
    printf("Initializing FAT File System...\n");
    fs_init(&fs);
    printf("File system initialized successfully!\n");
    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input! Please enter a number.\n");
            continue;
        }
        switch (choice) {
            case 1:
                handle_create_file(&fs);
                break;
            case 2:
                handle_delete_file(&fs);
                break;
            case 3:
                handle_write_file(&fs);
                break;
            case 4:
                handle_read_file(&fs);
                break;
            case 5:
                handle_create_directory(&fs);
                break;
            case 6:
                handle_delete_directory(&fs);
                break;
            case 7:
                fs_list_directory(&fs);
                break;
            case 8:
                fs_display_stats(&fs);
                break;
            case 9:
                handle_copy_file(&fs);
                break;
            case 10:
                handle_rename_file(&fs);
                break;
            case 11:
                fs_defragment(&fs);
                break;
            case 12:
                fat_display(&fs.fat);
                break;
            case 0:
                printf("\nExiting... Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
