@echo off

echo Building FAT File System Simulator...

if not exist obj mkdir obj
if not exist bin mkdir bin

echo Compiling fat.c...
gcc -Wall -Wextra -std=c11 -Iinclude -c src/fat.c -o obj/fat.o
if %errorlevel% neq 0 exit /b %errorlevel%

echo Compiling directory.c...
gcc -Wall -Wextra -std=c11 -Iinclude -c src/directory.c -o obj/directory.o
if %errorlevel% neq 0 exit /b %errorlevel%

echo Compiling file_operations.c...
gcc -Wall -Wextra -std=c11 -Iinclude -c src/file_operations.c -o obj/file_operations.o
if %errorlevel% neq 0 exit /b %errorlevel%

echo Compiling main.c...
gcc -Wall -Wextra -std=c11 -Iinclude -c src/main.c -o obj/main.o
if %errorlevel% neq 0 exit /b %errorlevel%

echo Linking...
gcc obj/fat.o obj/directory.o obj/file_operations.o obj/main.o -o bin/filesystem.exe
if %errorlevel% neq 0 exit /b %errorlevel%

echo Build complete!
echo Run with: bin\filesystem.exe
