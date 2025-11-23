@echo off

echo Cleaning build artifacts...

if exist obj (
    rmdir /s /q obj
    echo Removed obj directory
)

if exist bin (
    rmdir /s /q bin
    echo Removed bin directory
)

echo Clean complete!