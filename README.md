# BASIC Modern Notepad 

A simple, clean text editor built with C++ and Qt. It's not trying to be fancy - just a reliable notepad app that gets the job done with a few nice-to-have features.

## Features

- **Basic text editing**: Type, edit, and format text
- **File operations**: Create, open, save, and save-as functionality
- **Edit commands**: Undo, redo, cut, copy, paste, and select all
- **Format customization**:
  - Change font style and size
  - Adjust text color
  - Modify background color
- **Statistics**: Live character and word count in the status bar
- **Settings persistence**: Remembers your window size, position, and font preferences
- **Unsaved changes warning**: Prompts you to save before closing or opening new files

## Requirements

- **C++ Compiler** (GCC, Clang, or MSVC)
- **CMake** (version 3.10 or higher)
- **Qt 5** or **Qt 6** development libraries

## Compile with
```bash 
mkdir build
cd build
cmake ..
make
./ModernNotepad
```
### Installing Dependencies

#### Ubuntu/Debian:
```bash
sudo apt-get update
sudo apt-get install build-essential cmake qt6-base-dev
```



