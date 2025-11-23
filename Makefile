# Makefile for FAT File System Simulator

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
LDFLAGS = 

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
INC_DIR = include

TARGET = $(BIN_DIR)/filesystem.exe

SOURCES = $(wildcard $(SRC_DIR)/*.c)

OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(TARGET)

$(OBJ_DIR):
	@if not exist "$(OBJ_DIR)" mkdir "$(OBJ_DIR)"

$(BIN_DIR):
	@if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"

$(TARGET): $(OBJECTS) | $(BIN_DIR)
	@echo Linking $@...
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo Build complete!

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo Compiling $<...
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	@echo Running FAT File System Simulator...
	@$(TARGET)

clean:
	@echo Cleaning build artifacts...
	@if exist "$(OBJ_DIR)" rmdir /s /q "$(OBJ_DIR)"
	@if exist "$(BIN_DIR)" rmdir /s /q "$(BIN_DIR)"
	@echo Clean complete!

rebuild: clean all

help:
	@echo Available targets:
	@echo   all      - Build the project (default)
	@echo   run      - Build and run the program
	@echo   clean    - Remove all build artifacts
	@echo   rebuild  - Clean and rebuild everything
	@echo   help     - Display this help message

.PHONY: all run clean rebuild help

$(OBJ_DIR)/main.o: $(INC_DIR)/file_operations.h $(INC_DIR)/config.h $(INC_DIR)/fat.h $(INC_DIR)/directory.h
$(OBJ_DIR)/file_operations.o: $(INC_DIR)/file_operations.h $(INC_DIR)/config.h $(INC_DIR)/fat.h $(INC_DIR)/directory.h
$(OBJ_DIR)/fat.o: $(INC_DIR)/fat.h $(INC_DIR)/config.h
$(OBJ_DIR)/directory.o: $(INC_DIR)/directory.h $(INC_DIR)/config.h $(INC_DIR)/fat.h