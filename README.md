# FAT File System Simulator

## What This Thing Actually Does

### File Operations
Creates files. It deletes files. You can write to them, read from them. Groundbreaking stuff, really.
- Create files
- Delete files
- Write data
- Read data (and pretend it's useful)

### Directory Operations 
Yes, directories. Those things you have like 500 of on your desktop labeled "New Folder (37)". We got em.
- Create directories (organizational skills not included)
- Delete directories (commitment issues?)
- List everything with timestamps (for that authentic "I'm totally productive" aesthetic)

### FAT Management
This is the core...

- Dynamic block allocation 
- Block chaining 
- Free space tracking 
- Defragmentation 

### Bonus Features 
These weren't required but here we are, doing the most.

- File copying
- File renaming
- Defragmentation (making your fake hard drive slightly less fake)
- FAT table inspection

## Project Structure

```
asm02/
├── include/
│   ├── config.h            
│   ├── fat.h
│   ├── directory.h
│   └── file_operations.h
├── src/
│   ├── main.c
│   ├── fat.c
│   ├── directory.c
│   └── file_operations.c
├── obj/
├── bin/
├── Makefile
├── build.bat
├── .gitignore
└── clean.bat
```

## The Specs (AKA Limitations)
Check `include/config.h` if you want to mess with these numbers:

- Block size: 512 bytes
- Total blocks: 1024
- Max files: 128
- Filename length: 32 chars (so much for `final_final_ACTUAL_final_v3_revised.txt`)

Total capacity: 512 KB.

## Building This Disaster

### What You Need
- GCC compiler
- Make utility

### How To Build

#### The Easy Way (For Windows Peasants)
```bash
.\build.bat
```

#### The "I Have Make Installed" Way
```bash
make
make run
make clean
make rebuild
make help         # if you're lost
```

## Actually Running

```bash
.\bin\filesystem.exe
```

or
```bash
make run
```

### The Menu

You'll get a menu that looks like it's from 1995. Here's what each option does:

1. Create File 
2. Delete File 
3. Write to File
4. Read from File
5. Create Directory
6. Delete Directory
7. List Directory 
8. Display Statistics
9. Copy File 
10. Rename File
11. Defragment 
12. Display FAT Table
13. Exit 

## How This Actually Works

### The FAT Table 
Uses 16-bit FAT entries. Special values that actually matter:
- `0x0000` = block is free
- `0xFFFF` = end of file
- `0xFFFE` = bad block
- `0xFFFD` = reserved

Block 0 and 1 are reserved for important stuff (the FAT and root directory). Blocks 2-1023 are where your files actually live. It's like an apartment building but for data.

### Directory Entries
Each file/folder gets its own entry with:
- Name
- Type
- Starting block
- Size (in bytes)
- Timestamps (creation and modification)
- In-use flag 

### File Storage (Where Your Data Goes To Die)
Files get chopped up into 512-byte blocks and linked together via the FAT like some kind of digital treasure hunt. Big files span multiple blocks. Small files waste space in a single block. It's inefficient and we love it.

Max file size: ~500 KB (your iPhone photos are laughing)

### Memory Management (The Sad Truth)
Everything lives in RAM. Close the program, lose everything. No persistence, no backups, no mercy. It's like using a computer from the 80s except with modern hardware. Welcome to the simulation.

Uses first-fit block allocation which is just a fancy way of saying "finds the first available spot and calls it a day."

## Example Usage (For The Visual Learners)

```
1. Create "document.txt" (file creation speedrun)
2. Write "Hello, FAT file system!" to it (actually put something in there)
3. List directory (admire your work)
4. Read the file back (trust issues check)
5. Copy to "backup.txt" (paranoia mode activated)
6. Rename "document.txt" to "mydoc.txt" (rebrand)
7. Check statistics (watch numbers go up)
8. Defragment (satisfy your OCD)
9. Exit and lose everything (character development)
```

## Error Messages (When Things Go Wrong)

This thing actually handles errors instead of just crashing like a Tesla on autopilot:
- File not found (you probably typo'd)
- Already exists (get more creative with names)
- No space left (you filled up 512 KB somehow)
- Invalid operation (stop trying to break it)

Every error message is passive-aggressive by design.

## The Technical Stuff (For The Grade)

- Language: C11 (because we're sophisticated like that)
- Compiler: GCC with `-Wall -Wextra` (compiles with zero warnings because we're not animals)
- Memory: 512 KB (could fit on a floppy disk if those still existed)
- Platform: Windows (sorry Mac users, you're on your own)
- Architecture: Modular af (separates headers from implementations like a proper engineer)
- Code style: Consistent (we use auto-format, obviously)

## Project Structure (The Organized Chaos)

```
asm02/
├── include/              <- header files (the contracts)
│   ├── Config.h          <- all the magic numbers
│   ├── FAT.h             <- FAT table stuff
│   ├── Directory.h       <- directory entry things
│   └── file_operations.h <- high-level file ops
├── src/                  <- actual implementations
│   ├── main.c            <- the interactive menu
│   ├── fat.c             <- FAT implementation
│   ├── directory.c       <- directory management
│   └── file_operations.c <- file system operations
├── obj/                  <- compiled object files (git ignored)
├── bin/                  <- the final executable (also ignored)
├── build.bat             <- one-click build script
├── clean.bat             <- nuke everything script
└── Makefile              <- for the make enthusiasts
```

## What You're Actually Grading

Core requirements: all implemented and working
Bonus features: all four of them (overachiever energy)
Code quality: clean, commented, modular
Documentation: you're reading it
Build system: multiple options because options are nice
Testing: verified and working (check TEST_RESULTS.md)

## Known Issues (The Honest Section)

1. No persistent storage - close = data gone (feature not bug)
2. Only one directory - no subdirectories (we kept it simple)
3. 512 KB limit - can't store your Spotify playlist (sad)
4. No file permissions - everyone has root access (chaos mode)
5. RAM only - your pagefile is crying

## Why This Exists

Operating Systems assignment. Simulating a FAT file system from scratch. Building character. Learning pain. Getting that grade.

## Final Notes

This was built with nothing but determination, Stack Overflow, and the burning desire to never have to do this again. It compiles, it runs, it works. What more do you want?

If you're reading this trying to copy for your own assignment: don't. Your prof will know. Trust.

---

Built with spite and caffeine. OS Assignment 2, 2025.
No AIs were harmed in the making of this project (they did most of the work).
