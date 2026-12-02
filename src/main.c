#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_PATH 4096
#define BUFFER_SIZE 1024


// ========================================
// INPUT
// ========================================

void get_input(const char *label, char *out, int size) {

    printf("%s", label);

    if (fgets(out, size, stdin) == NULL) {
        out[0] = '\0';
        return;
    }

    for (int i = 0; out[i] != '\0'; i++) {

        if (out[i] == '\n') {
            out[i] = '\0';
            break;
        }
    }
}


// ========================================
// F01 - CURRENT DIRECTORY
// ========================================

void show_current_directory(void) {

    char path[MAX_PATH];

    if (getcwd(path, sizeof(path)) == NULL) {
        perror("getcwd");
        return;
    }

    printf("\nCurrent Directory: %s\n", path);
}


// ========================================
// F02 - DIRECTORY LISTING
// ========================================

void list_directory(void) {

    DIR *directory = opendir(".");

    if (directory == NULL) {
        perror("opendir");
        return;
    }

    struct dirent *entry;

    printf("\n[ DIRECTORY CONTENTS ]\n\n");

    while (1) {

        errno = 0;
        entry = readdir(directory);

        if (entry == NULL) {

            if (errno != 0) {
                perror("readdir");
            }

            break;
        }

        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        printf("%s\n", entry->d_name);
    }

    if (closedir(directory) == -1) {
        perror("closedir");
    }
}


// ========================================
// F03 - FILE INFORMATION
// ========================================

void show_file_information(void) {

    char path[MAX_PATH];
    struct stat info;

    get_input("Enter file path: ", path, MAX_PATH);

    if (path[0] == '\0') {
        return;
    }

    if (stat(path, &info) == -1) {
        perror("stat");
        return;
    }

    printf("\n[ FILE INFORMATION ]\n");

    printf("Path: %s\n", path);

    if (S_ISDIR(info.st_mode)) {
        printf("Type: Directory\n");
    }
    else if (S_ISREG(info.st_mode)) {
        printf("Type: File\n");
    }
    else {
        printf("Type: Other\n");
    }

    printf("Size: %lld bytes\n", (long long)info.st_size);

    printf("Permissions: %03o\n",
           (unsigned int)(info.st_mode & 0777));
}


// ========================================
// F04 - DIRECTORY NAVIGATION
// ========================================

void change_directory(void) {

    char path[MAX_PATH];

    get_input("Enter directory path: ", path, MAX_PATH);

    if (path[0] == '\0') {
        return;
    }

    if (chdir(path) == -1) {
        perror("chdir");
        return;
    }

    show_current_directory();
}


// ========================================
// F05 - CREATE FILE
// ========================================

void create_file(void) {

    char path[MAX_PATH];

    get_input("Enter new file path: ", path, MAX_PATH);

    if (path[0] == '\0') {
        return;
    }

    FILE *file = fopen(path, "wx");

    if (file == NULL) {
        perror("fopen");
        return;
    }

    fclose(file);

    printf("File created successfully.\n");
}


// ========================================
// F06 - CREATE DIRECTORY
// ========================================

void create_directory(void) {

    char path[MAX_PATH];

    get_input("Enter new directory path: ", path, MAX_PATH);

    if (path[0] == '\0') {
        return;
    }

    if (mkdir(path, 0755) == -1) {
        perror("mkdir");
        return;
    }

    printf("Directory created successfully.\n");
}


// ========================================
// F07 - COPY FILE
// ========================================

void copy_file(void) {

    char source_path[MAX_PATH];
    char destination_path[MAX_PATH];
    char buffer[BUFFER_SIZE];

    get_input("Source file: ", source_path, MAX_PATH);
    get_input("Destination file: ", destination_path, MAX_PATH);

    if (source_path[0] == '\0' ||
        destination_path[0] == '\0') {
        return;
    }

    FILE *source = fopen(source_path, "rb");

    if (source == NULL) {
        perror("open source");
        return;
    }

    FILE *destination = fopen(destination_path, "wbx");

    if (destination == NULL) {
        perror("create destination");
        fclose(source);
        return;
    }

    size_t bytes_read;
    int copy_successful = 1;

    while (1) {

        bytes_read = fread(buffer, 1, sizeof(buffer), source);

        if (bytes_read == 0) {
            break;
        }

        size_t bytes_written = fwrite(
            buffer,
            1,
            bytes_read,
            destination
        );

        if (bytes_written != bytes_read) {
            printf("Could not write all data.\n");
            copy_successful = 0;
            break;
        }
    }

    if (ferror(source)) {
        printf("Could not read the source file.\n");
        copy_successful = 0;
    }

    if (fclose(source) != 0) {
        perror("close source");
        copy_successful = 0;
    }

    if (fclose(destination) != 0) {
        perror("close destination");
        copy_successful = 0;
    }

    if (copy_successful == 0) {
        remove(destination_path);
        return;
    }

    printf("File copied successfully.\n");
}


// ========================================
// F08 - RENAME / MOVE
// ========================================

void rename_or_move(void) {

    char old_path[MAX_PATH];
    char new_path[MAX_PATH];

    get_input("Current path: ", old_path, MAX_PATH);
    get_input("New path: ", new_path, MAX_PATH);

    if (old_path[0] == '\0' ||
        new_path[0] == '\0') {
        return;
    }

    if (access(new_path, F_OK) == 0) {
        printf("Destination already exists.\n");
        return;
    }

    if (rename(old_path, new_path) == -1) {
        perror("rename");
        return;
    }

    printf("Rename / Move completed.\n");
}


// ========================================
// F09 - DELETE FILE
// ========================================

void delete_file(void) {

    char path[MAX_PATH];

    get_input("File path to delete: ", path, MAX_PATH);

    if (path[0] == '\0') {
        return;
    }

    if (unlink(path) == -1) {
        perror("unlink");
        return;
    }

    printf("File deleted successfully.\n");
}


// ========================================
// F10 - DELETE EMPTY DIRECTORY
// ========================================

void delete_empty_directory(void) {

    char path[MAX_PATH];

    get_input("Directory path to delete: ", path, MAX_PATH);

    if (path[0] == '\0') {
        return;
    }

    if (rmdir(path) == -1) {
        perror("rmdir");
        return;
    }

    printf("Directory deleted successfully.\n");
}


// ========================================
// MAIN
// ========================================

int main(void) {

    char input[32];
    int choice;

    while (1) {

        printf("\n========================================\n");
        printf("           FILE MANAGER MINI\n");
        printf("========================================\n");

        printf("[1]  Show Current Directory\n");
        printf("[2]  List Directory\n");
        printf("[3]  File Information\n");
        printf("[4]  Change Directory\n");
        printf("[5]  Create File\n");
        printf("[6]  Create Directory\n");
        printf("[7]  Copy File\n");
        printf("[8]  Rename / Move\n");
        printf("[9]  Delete File\n");
        printf("[10] Delete Empty Directory\n");
        printf("[0]  Exit\n");

        printf("\nSelect an option: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        if (sscanf(input, "%d", &choice) != 1) {
            printf("Please enter a number.\n");
            continue;
        }

        switch (choice) {

            case 1:
                show_current_directory();
                break;

            case 2:
                list_directory();
                break;

            case 3:
                show_file_information();
                break;

            case 4:
                change_directory();
                break;

            case 5:
                create_file();
                break;

            case 6:
                create_directory();
                break;

            case 7:
                copy_file();
                break;

            case 8:
                rename_or_move();
                break;

            case 9:
                delete_file();
                break;

            case 10:
                delete_empty_directory();
                break;

            case 0:
                printf("Exiting File Manager...\n");
                return 0;

            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}